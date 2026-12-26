package main

import (
	"crypto/sha256"
	"encoding/hex"
	"fmt"
	"strconv"
	"strings"
)

const (
	relName  = "0.0003"
	bootName = "infinit-os-0.0003.img"
	dataName = "infinit-os-0.0003-data.img"
	bootURL  = "https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003.img"
	dataURL  = "https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/infinit-os-0.0003-data.img"
	sumURL   = "https://github.com/tatorinfinit/Infinit-OS/releases/download/0.0003/SHA256SUMS"
	bootSum  = "61f0f9710d675510576b8a73264a5aa6916ae630c04c16bb2b7530d2b41bbe7a"
	dataSum  = "3b49302ed9099382371e04c539a732b1ef738dcd68f94fb8077c5d464ac9ee4a"
	bootSize = 8388608
	dataSize = 67108864
	martRoot = "https://raw.githubusercontent.com/tatorinfinit/Infinit-OS/marts/"
	phrase   = "USE THIS DISK"
)

type Part struct {
	Name  string
	Mount string
	Size  uint64
}

type Disk struct {
	Name      string
	Path      string
	Size      uint64
	Removable bool
	Running   bool
	Parts     []Part
}

type MartItem struct {
	Name string
	Size int64
	Rel  string
}

func sha256hex(b []byte) string {
	sum := sha256.Sum256(b)
	return hex.EncodeToString(sum[:])
}

func parseSums(text string) map[string]string {
	out := map[string]string{}
	for _, line := range strings.Split(text, "\n") {
		f := strings.Fields(line)
		if len(f) < 2 || len(f[0]) != 64 {
			continue
		}
		out[f[len(f)-1]] = strings.ToLower(f[0])
	}
	return out
}

func parseManifest(text string) ([]MartItem, error) {
	var items []MartItem
	seen := map[string]bool{}
	for _, line := range strings.Split(text, "\n") {
		line = strings.TrimRight(line, "\r")
		line = strings.TrimSpace(line)
		if line == "" || strings.HasPrefix(line, "#") {
			continue
		}
		f := strings.Fields(line)
		if len(f) != 2 {
			return nil, fmt.Errorf("manifest line needs a name and a size")
		}
		n, err := strconv.ParseInt(f[1], 10, 64)
		if err != nil || n < 0 {
			return nil, fmt.Errorf("bad size for %s", f[0])
		}
		if !goodLeaf(f[0]) || seen[f[0]] {
			return nil, fmt.Errorf("bad name %s", f[0])
		}
		seen[f[0]] = true
		items = append(items, MartItem{Name: f[0], Size: n, Rel: "public/" + f[0]})
	}
	if len(items) == 0 {
		return nil, fmt.Errorf("manifest is empty")
	}
	return items, nil
}

func goodLeaf(name string) bool {
	if name == "" || name == "." || name == ".." || len(name) > 39 {
		return false
	}
	if strings.ContainsAny(name, "/\\ \t") {
		return false
	}
	return true
}

func looksLikeISO(name string, b []byte) bool {
	low := strings.ToLower(name)
	if strings.HasSuffix(low, ".iso") || strings.HasSuffix(low, ".zip") {
		return true
	}
	n := len(b)
	if n > 64*1024 {
		n = 64 * 1024
	}
	head := strings.ToUpper(string(b[:n]))
	return strings.Contains(head, "CD001") || strings.Contains(head, "EL TORITO")
}

func looksLikeBoot(b []byte) bool {
	if len(b) < 512 || b[510] != 0x55 || b[511] != 0xAA {
		return false
	}
	n := len(b)
	if n > 64*1024 {
		n = 64 * 1024
	}
	return strings.Contains(string(b[:n]), "infinit")
}

func checkOfficialBoot(b []byte) error {
	if len(b) != bootSize {
		return fmt.Errorf("boot image is %d bytes, the published image is %d", len(b), bootSize)
	}
	if sha256hex(b) != bootSum {
		return fmt.Errorf("boot image does not match the published SHA256")
	}
	if looksLikeISO(bootName, b) || !looksLikeBoot(b) {
		return fmt.Errorf("boot image does not look like infinit OS")
	}
	return nil
}

func checkOfficialData(b []byte) error {
	if len(b) != dataSize {
		return fmt.Errorf("data image is %d bytes, the published image is %d", len(b), dataSize)
	}
	if sha256hex(b) != dataSum {
		return fmt.Errorf("data image does not match the published SHA256")
	}
	if looksLikeISO(dataName, b) {
		return fmt.Errorf("that file is an ISO or a zip, not the data disk")
	}
	return nil
}

func checkUserBoot(name string, b []byte) error {
	if looksLikeISO(name, b) {
		return fmt.Errorf("that file is an ISO or a zip. The USB write uses the boot image, not the ISO")
	}
	if len(b) < 512 || len(b) > 64*1024*1024 || len(b)%512 != 0 {
		return fmt.Errorf("a boot image is a whole disk, 512-byte sectors, at most 64 MiB")
	}
	if !looksLikeBoot(b) {
		return fmt.Errorf("that file does not have the infinit OS boot signature")
	}
	return nil
}

func checkSumsFile(text string) error {
	m := parseSums(text)
	if m[bootName] != bootSum || m[dataName] != dataSum {
		return fmt.Errorf("the published checksum list does not match this installer")
	}
	return nil
}

func slashPath(p string) string {
	p = strings.ReplaceAll(p, "\\", "/")
	for strings.Contains(p, "//") {
		p = strings.ReplaceAll(p, "//", "/")
	}
	return p
}

func isBannedDir(path string) bool {
	p := strings.ToLower(slashPath(strings.TrimSpace(path)))
	if len(p) >= 2 && p[1] == ':' {
		p = p[2:]
	}
	if p == "" || p == "/" || p == "." {
		return true
	}
	banned := []string{
		"/bin", "/sbin", "/usr", "/etc", "/boot", "/lib", "/lib64",
		"/opt", "/root", "/proc", "/sys", "/dev", "/run", "/var",
		"/windows", "/program files", "/program files (x86)", "/programdata",
	}
	for _, b := range banned {
		if p == b || strings.HasPrefix(p, b+"/") {
			return true
		}
	}
	return false
}

func looksLikePartition(path string) bool {
	p := slashPath(path)
	base := p
	if i := strings.LastIndex(p, "/"); i >= 0 {
		base = p[i+1:]
	}
	base = strings.ToLower(base)
	if strings.Contains(base, "partition") {
		return true
	}
	if strings.HasPrefix(base, "nvme") || strings.HasPrefix(base, "mmcblk") {
		i := strings.LastIndex(base, "p")
		if i < 0 || i == len(base)-1 {
			return false
		}
		for _, r := range base[i+1:] {
			if !isDigit(r) {
				return false
			}
		}
		return true
	}
	if strings.HasPrefix(base, "sd") || strings.HasPrefix(base, "hd") || strings.HasPrefix(base, "vd") {
		return len(base) > 3 && isDigit(rune(base[len(base)-1]))
	}
	return false
}

func isDigit(r rune) bool { return r >= '0' && r <= '9' }

func chooseDisk(disks []Disk, answer string) (Disk, bool, error) {
	answer = strings.TrimSpace(answer)
	override := false
	if strings.Contains(answer, phrase) {
		override = true
		answer = strings.TrimSpace(strings.ReplaceAll(answer, phrase, ""))
	}
	if answer == "" {
		return Disk{}, false, fmt.Errorf("type a disk from the list")
	}
	if looksLikePartition(answer) {
		return Disk{}, false, fmt.Errorf("the boot image is a whole disk. It is not written into one partition")
	}
	var d Disk
	found := false
	if n, err := strconv.Atoi(answer); err == nil {
		if n >= 1 && n <= len(disks) {
			d = disks[n-1]
			found = true
		}
	}
	if !found {
		for _, one := range disks {
			if one.Path == answer || one.Name == answer || slashPath(one.Path) == slashPath(answer) {
				d = one
				found = true
				break
			}
		}
	}
	if !found {
		return Disk{}, false, fmt.Errorf("that disk is not in the list")
	}
	if d.Running {
		return Disk{}, false, fmt.Errorf("that disk is the system you are using now. I will not erase it. Pick a USB stick or another disk")
	}
	if !d.Removable && len(d.Parts) > 0 && !override {
		return Disk{}, false, fmt.Errorf("that disk has partitions. Type the disk and %s if those partitions should be erased", phrase)
	}
	return d, override, nil
}

func httpish(url string) bool {
	u := strings.ToLower(strings.TrimSpace(url))
	return strings.HasPrefix(u, "https://") || strings.HasPrefix(u, "http://")
}

func selectItems(items []MartItem, answer string) ([]MartItem, error) {
	answer = strings.TrimSpace(answer)
	if answer == "" {
		return nil, fmt.Errorf("type all, or the file names")
	}
	if strings.EqualFold(answer, "all") {
		return items, nil
	}
	want := strings.Fields(answer)
	var out []MartItem
	for _, w := range want {
		hit := false
		for _, it := range items {
			if it.Name == w {
				out = append(out, it)
				hit = true
				break
			}
		}
		if !hit {
			return nil, fmt.Errorf("not in the catalog: %s", w)
		}
	}
	return out, nil
}

func protectedMount(m string) bool {
	switch slashPath(m) {
	case "/", "/boot", "/usr", "/home", "/var", "/opt", "/etc", "/root":
		return true
	default:
		return false
	}
}
