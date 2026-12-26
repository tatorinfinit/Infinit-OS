package main

import (
	"bytes"
	"os"
	"path/filepath"
	"strings"
	"testing"
)

func TestQuitAndMartInstall(t *testing.T) {
	var out bytes.Buffer
	if run(strings.NewReader("3\n"), &out, Host{}) != 0 {
		t.Fatal(out.String())
	}
	if !strings.Contains(out.String(), "Nothing was written.") {
		t.Fatal(out.String())
	}

	dir := t.TempDir()
	manifest := []byte("note.txt 5\n")
	note := []byte("hello")
	readme := []byte("# infinitmart\n")
	h := Host{
		Home: dir,
		Get: func(url string) ([]byte, error) {
			switch {
			case strings.HasSuffix(url, "public/manifest"):
				return manifest, nil
			case strings.HasSuffix(url, "public/note.txt"):
				return note, nil
			case strings.HasSuffix(url, "README.md"):
				return readme, nil
			default:
				t.Fatalf("unexpected %s", url)
			}
			return nil, nil
		},
		WriteTree: writeTree,
		Exists:    func(string) bool { return false },
	}
	script := "2\ngithub\nhome\nall\nYES\n"
	out.Reset()
	if run(strings.NewReader(script), &out, h) != 0 {
		t.Fatal(out.String())
	}
	got, err := os.ReadFile(filepath.Join(dir, "infinitmart", "public", "note.txt"))
	if err != nil || string(got) != "hello" {
		t.Fatal(err, got)
	}
	man, err := os.ReadFile(filepath.Join(dir, "infinitmart", "public", "manifest"))
	if err != nil || string(man) != "note.txt 5\n" {
		t.Fatal(err, string(man))
	}
	if !strings.Contains(out.String(), "No disk was changed.") {
		t.Fatal(out.String())
	}
}

func TestRunningDiskIsNotWritten(t *testing.T) {
	var wrote string
	h := Host{
		Admin: func() bool { return true },
		Disks: func() ([]Disk, error) {
			return []Disk{{Name: "sda", Path: "/dev/sda", Running: true, Parts: []Part{{Name: "/dev/sda1", Mount: "/"}}}}, nil
		},
		WriteDisk: func(path string, image []byte, unmount []string) error {
			wrote = path
			return nil
		},
	}
	var out bytes.Buffer
	if run(strings.NewReader("1\ngithub\n"), &out, h) == 0 {
		t.Fatal("should stop")
	}
	if wrote != "" {
		t.Fatal("wrote", wrote)
	}
	if !strings.Contains(out.String(), "will not erase it") {
		t.Fatal(out.String())
	}
}

func TestUSBPlanWaitsForYes(t *testing.T) {
	var wrote bool
	h := Host{
		Admin: func() bool { return true },
		Disks: func() ([]Disk, error) {
			return []Disk{
				{Name: "sda", Path: "/dev/sda", Running: true},
				{Name: "sdb", Path: "/dev/sdb", Removable: true, Size: 16 << 30},
			}, nil
		},
		Get: func(url string) ([]byte, error) {
			t.Fatal("downloaded before YES")
			return nil, nil
		},
		WriteDisk: func(string, []byte, []string) error {
			wrote = true
			return nil
		},
	}
	var out bytes.Buffer
	script := "1\ngithub\n1\nno\nno\n"
	run(strings.NewReader(script), &out, h)
	if wrote {
		t.Fatal("wrote without YES")
	}
	if !strings.Contains(out.String(), "Type YES") {
		t.Fatal(out.String())
	}
}
