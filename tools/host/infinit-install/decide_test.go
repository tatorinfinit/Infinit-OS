package main

import (
	"os"
	"strings"
	"testing"
)

func TestManifestAndSums(t *testing.T) {
	items, err := parseManifest("mart.tpl 10\nupdate.tpl 20\n")
	if err != nil || len(items) != 2 || items[0].Rel != "public/mart.tpl" {
		t.Fatalf("manifest %+v %v", items, err)
	}
	if _, err := parseManifest("a/b 1"); err == nil {
		t.Fatal("slash name")
	}
	text := bootSum + "  " + bootName + "\n" + dataSum + "  " + dataName + "\n"
	if err := checkSumsFile(text); err != nil {
		t.Fatal(err)
	}
	if err := checkSumsFile(bootSum + "  other.img\n"); err == nil {
		t.Fatal("sums should fail")
	}
}

func TestBootImageRules(t *testing.T) {
	img := make([]byte, 4096)
	img[510] = 0x55
	img[511] = 0xAA
	copy(img[200:], []byte("infinit OS"))
	if !looksLikeBoot(img) {
		t.Fatal("signature")
	}
	if err := checkUserBoot("disk.img", img); err != nil {
		t.Fatal(err)
	}
	if err := checkUserBoot("os.iso", img); err == nil {
		t.Fatal("iso name")
	}
	iso := []byte("something CD001 rest")
	if !looksLikeISO("x.bin", iso) {
		t.Fatal("cd001")
	}
	p := "/home/oem/Desktop/infinit-os/dist/builds/0.0003/infinit-os-0.0003.img"
	if b, err := os.ReadFile(p); err == nil {
		if err := checkOfficialBoot(b); err != nil {
			t.Fatal(err)
		}
	}
	isoPath := "/home/oem/Desktop/infinit-os/dist/builds/0.0003/infinit-os-0.0003.iso"
	if b, err := os.ReadFile(isoPath); err == nil {
		if err := checkOfficialBoot(b); err == nil {
			t.Fatal("iso passed as boot")
		}
		if err := checkUserBoot("infinit-os-0.0003.iso", b); err == nil {
			t.Fatal("user iso")
		}
	}
}

func TestDiskChoice(t *testing.T) {
	disks := []Disk{
		{Name: "sda", Path: "/dev/sda", Running: true, Parts: []Part{{Name: "sda1", Mount: "/"}}},
		{Name: "sdb", Path: "/dev/sdb", Removable: true},
		{Name: "sdc", Path: "/dev/sdc", Parts: []Part{{Name: "sdc1"}}},
	}
	if _, _, err := chooseDisk(disks, "1"); err == nil {
		t.Fatal("running disk")
	}
	if _, _, err := chooseDisk(disks, "/dev/sda"); err == nil {
		t.Fatal("running path")
	}
	d, over, err := chooseDisk(disks, "2")
	if err != nil || d.Path != "/dev/sdb" || over {
		t.Fatalf("usb %+v %v %v", d, over, err)
	}
	if _, _, err := chooseDisk(disks, "3"); err == nil {
		t.Fatal("fixed disk needs the phrase")
	}
	d, over, err = chooseDisk(disks, "/dev/sdc "+phrase)
	if err != nil || d.Path != "/dev/sdc" || !over {
		t.Fatalf("phrase %+v %v %v", d, over, err)
	}
	if _, _, err := chooseDisk(disks, "/dev/sdb1"); err == nil {
		t.Fatal("partition")
	}
	if _, _, err := chooseDisk(disks, "/dev/nvme0n1p2"); err == nil {
		t.Fatal("nvme partition")
	}
}

func TestMartSelectAndBan(t *testing.T) {
	if !isBannedDir(`/Windows/System32`) || !isBannedDir("/usr/bin") || !isBannedDir("/") {
		t.Fatal("banned")
	}
	if isBannedDir(`/home/oem/infinitmart`) || isBannedDir(`C:/infinitmart`) {
		t.Fatal("home and a new folder are allowed")
	}
	items := []MartItem{{Name: "mart.tpl", Size: 3}, {Name: "update.tpl", Size: 4}}
	got, err := selectItems(items, "all")
	if err != nil || len(got) != 2 {
		t.Fatal(err)
	}
	got, err = selectItems(items, "update.tpl")
	if err != nil || len(got) != 1 || got[0].Name != "update.tpl" {
		t.Fatal(got, err)
	}
	if _, err := selectItems(items, "nope.tpl"); err == nil {
		t.Fatal("missing name")
	}
	if !httpish("https://example.com/a") || httpish("file:///etc/passwd") {
		t.Fatal("url scheme")
	}
	if !strings.Contains(phrase, "USE THIS DISK") {
		t.Fatal("phrase")
	}
}
