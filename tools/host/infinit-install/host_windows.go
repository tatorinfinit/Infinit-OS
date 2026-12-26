//go:build windows

package main

import (
	"fmt"
	"os"
	"strings"
	"syscall"
	"unsafe"
)

const (
	genericRead      = 0x80000000
	genericWrite     = 0x40000000
	fileShareRead    = 0x00000001
	fileShareWrite   = 0x00000002
	openExisting     = 3
	driveRemovable   = 2
	ioctlDiskLength  = 0x0007407C
	ioctlDiskExtents = 0x00560000
	fsctlLockVolume  = 0x00090018
	fsctlDismount    = 0x00090020
	flagNoBuffer     = 0x20000000
	flagWriteThrough = 0x80000000
)

var (
	kernel32       = syscall.NewLazyDLL("kernel32.dll")
	shell32        = syscall.NewLazyDLL("shell32.dll")
	procDrives     = kernel32.NewProc("GetLogicalDrives")
	procDriveType  = kernel32.NewProc("GetDriveTypeW")
	procCreateFile = kernel32.NewProc("CreateFileW")
	procDevIo      = kernel32.NewProc("DeviceIoControl")
	procClose      = kernel32.NewProc("CloseHandle")
	procAdmin      = shell32.NewProc("IsUserAnAdmin")
)

type diskExtent struct {
	DiskNumber     uint32
	_              uint32
	StartingOffset int64
	ExtentLength   int64
}

type diskExtents struct {
	Number uint32
	_      uint32
	First  diskExtent
}

func listDisks() ([]Disk, error) {
	sys := strings.ToUpper(os.Getenv("SystemDrive"))
	if sys == "" {
		sys = "C:"
	}
	mask, _, _ := procDrives.Call()
	type letter struct {
		name string
		disk uint32
		rem  bool
		run  bool
	}
	var letters []letter
	for i := 0; i < 26; i++ {
		if mask&(1<<uint(i)) == 0 {
			continue
		}
		name := string(rune('A'+i)) + ":"
		p, err := syscall.UTF16PtrFromString(name + `\`)
		if err != nil {
			continue
		}
		kind, _, _ := procDriveType.Call(uintptr(unsafe.Pointer(p)))
		if kind != driveRemovable && kind != 3 {
			continue
		}
		n, ok := volumeDisk(name)
		if !ok {
			continue
		}
		letters = append(letters, letter{
			name: name, disk: n,
			rem: kind == driveRemovable,
			run: strings.EqualFold(name, sys),
		})
	}
	by := map[uint32]*Disk{}
	var order []uint32
	for _, L := range letters {
		d := by[L.disk]
		if d == nil {
			path := fmt.Sprintf(`\\.\PhysicalDrive%d`, L.disk)
			d = &Disk{Name: fmt.Sprintf("PhysicalDrive%d", L.disk), Path: path, Size: physicalSize(L.disk)}
			by[L.disk] = d
			order = append(order, L.disk)
		}
		if L.rem {
			d.Removable = true
		}
		if L.run {
			d.Running = true
		}
		d.Parts = append(d.Parts, Part{Name: L.name + `\`, Mount: L.name + `\`})
	}
	var out []Disk
	for _, n := range order {
		out = append(out, *by[n])
	}
	return out, nil
}

func volumeDisk(letter string) (uint32, bool) {
	path := `\\.\` + letter
	h := openHandle(path, genericRead, fileShareRead|fileShareWrite, 0)
	if h == syscall.InvalidHandle {
		return 0, false
	}
	defer procClose.Call(uintptr(h))
	var ext diskExtents
	var got uint32
	r, _, _ := procDevIo.Call(uintptr(h), ioctlDiskExtents, 0, 0, uintptr(unsafe.Pointer(&ext)), unsafe.Sizeof(ext), uintptr(unsafe.Pointer(&got)), 0)
	if r == 0 || ext.Number == 0 {
		return 0, false
	}
	return ext.First.DiskNumber, true
}

func physicalSize(n uint32) uint64 {
	path := fmt.Sprintf(`\\.\PhysicalDrive%d`, n)
	h := openHandle(path, genericRead, fileShareRead|fileShareWrite, 0)
	if h == syscall.InvalidHandle {
		return 0
	}
	defer procClose.Call(uintptr(h))
	var length int64
	var got uint32
	r, _, _ := procDevIo.Call(uintptr(h), ioctlDiskLength, 0, 0, uintptr(unsafe.Pointer(&length)), unsafe.Sizeof(length), uintptr(unsafe.Pointer(&got)), 0)
	if r == 0 || length < 0 {
		return 0
	}
	return uint64(length)
}

func openHandle(path string, access, share uint32, flags uint32) syscall.Handle {
	p, err := syscall.UTF16PtrFromString(path)
	if err != nil {
		return syscall.InvalidHandle
	}
	h, _, _ := procCreateFile.Call(uintptr(unsafe.Pointer(p)), uintptr(access), uintptr(share), 0, openExisting, uintptr(flags), 0)
	return syscall.Handle(h)
}

func isAdmin() bool {
	r, _, _ := procAdmin.Call()
	return r != 0
}

func writeDisk(path string, image []byte, unmount []string) error {
	if !strings.Contains(strings.ToLower(path), "physicaldrive") {
		return fmt.Errorf("not a whole disk: %s", path)
	}
	for _, m := range unmount {
		if protectedMount(strings.TrimRight(m, `\`)) || strings.HasPrefix(strings.ToUpper(m), strings.ToUpper(os.Getenv("SystemDrive"))) {
			return fmt.Errorf("refusing to unmount %s", m)
		}
		vol := `\\.\` + strings.TrimRight(m, `\`)
		h := openHandle(vol, genericRead|genericWrite, fileShareRead|fileShareWrite, 0)
		if h == syscall.InvalidHandle {
			return fmt.Errorf("could not open %s", m)
		}
		var got uint32
		r, _, _ := procDevIo.Call(uintptr(h), fsctlDismount, 0, 0, 0, 0, uintptr(unsafe.Pointer(&got)), 0)
		procClose.Call(uintptr(h))
		if r == 0 {
			return fmt.Errorf("could not unmount %s", m)
		}
	}
	h := openHandle(path, genericRead|genericWrite, fileShareRead|fileShareWrite, flagNoBuffer|flagWriteThrough)
	if h == syscall.InvalidHandle {
		return fmt.Errorf("could not open %s. Run as administrator, and close programs using that disk", path)
	}
	defer procClose.Call(uintptr(h))
	if uint64(physicalSize(diskNumber(path))) < uint64(len(image)) && physicalSize(diskNumber(path)) != 0 {
		return fmt.Errorf("that disk is smaller than the image")
	}
	// Sector-sized writes. The image length is a multiple of 512.
	const chunk = 1024 * 1024
	var off int64
	for off < int64(len(image)) {
		n := chunk
		if off+int64(n) > int64(len(image)) {
			n = int(int64(len(image)) - off)
		}
		var wrote uint32
		buf := image[off : off+int64(n)]
		wh, err := syscall.Write(h, buf)
		if err != nil || wh != len(buf) {
			return fmt.Errorf("the disk write stopped")
		}
		_ = wrote
		off += int64(n)
	}
	syscall.Fsync(h)
	return nil
}

func diskNumber(path string) uint32 {
	i := strings.LastIndex(path, "PhysicalDrive")
	if i < 0 {
		return 0
	}
	var n uint32
	fmt.Sscanf(path[i:], "PhysicalDrive%d", &n)
	return n
}
