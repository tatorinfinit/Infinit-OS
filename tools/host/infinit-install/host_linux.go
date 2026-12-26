//go:build linux

package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
	"syscall"
	"unsafe"
)

func listDisks() ([]Disk, error) {
	mounts := readMounts()
	entries, err := os.ReadDir("/sys/block")
	if err != nil {
		return nil, err
	}
	var disks []Disk
	for _, e := range entries {
		name := e.Name()
		if strings.HasPrefix(name, "loop") || strings.HasPrefix(name, "ram") || strings.HasPrefix(name, "fd") || strings.HasPrefix(name, "sr") {
			continue
		}
		base := "/sys/block/" + name
		var parts []Part
		sub, _ := os.ReadDir(base)
		running := false
		for _, s := range sub {
			pn := s.Name()
			if !strings.HasPrefix(pn, name) {
				continue
			}
			pp := "/dev/" + pn
			mount := mounts[pp]
			if mount == "/" || mount == "/boot" || mount == "/usr" {
				running = true
			}
			parts = append(parts, Part{Name: pp, Mount: mount, Size: sysfsSectors(base + "/" + pn + "/size")})
		}
		rem := strings.TrimSpace(sysfsText(base+"/removable")) == "1"
		disks = append(disks, Disk{
			Name: name, Path: "/dev/" + name,
			Size:      sysfsSectors(base + "/size"),
			Removable: rem, Running: running, Parts: parts,
		})
	}
	return disks, nil
}

func readMounts() map[string]string {
	b, err := os.ReadFile("/proc/self/mountinfo")
	out := map[string]string{}
	if err != nil {
		return out
	}
	for _, line := range strings.Split(string(b), "\n") {
		parts := strings.Split(line, " - ")
		if len(parts) != 2 {
			continue
		}
		left := strings.Fields(parts[0])
		right := strings.Fields(parts[1])
		if len(left) < 5 || len(right) < 2 {
			continue
		}
		src := right[1]
		if strings.HasPrefix(src, "/dev/") {
			out[src] = left[4]
		}
	}
	return out
}

func sysfsText(path string) string {
	b, err := os.ReadFile(path)
	if err != nil {
		return ""
	}
	return string(b)
}

func sysfsSectors(path string) uint64 {
	n, err := strconv.ParseUint(strings.TrimSpace(sysfsText(path)), 10, 64)
	if err != nil {
		return 0
	}
	return n * 512
}

func isAdmin() bool { return os.Geteuid() == 0 }

func writeDisk(path string, image []byte, unmount []string) error {
	st, err := os.Stat(path)
	if err != nil {
		return err
	}
	if st.Mode()&os.ModeDevice == 0 || st.Mode()&os.ModeCharDevice != 0 {
		return fmt.Errorf("not a whole disk: %s", path)
	}
	for _, m := range unmount {
		if protectedMount(m) {
			return fmt.Errorf("refusing to unmount %s", m)
		}
		if err := syscall.Unmount(m, 0); err != nil {
			return fmt.Errorf("could not unmount %s", m)
		}
	}
	out, err := os.OpenFile(path, os.O_RDWR, 0)
	if err != nil {
		return err
	}
	defer out.Close()
	var sz uint64
	_, _, errno := syscall.Syscall(syscall.SYS_IOCTL, out.Fd(), 0x80081272, uintptr(unsafe.Pointer(&sz)))
	if errno != 0 {
		return fmt.Errorf("could not read the disk size")
	}
	if sz < uint64(len(image)) {
		return fmt.Errorf("that disk is smaller than the image")
	}
	if _, err := out.Write(image); err != nil {
		return err
	}
	return out.Sync()
}
