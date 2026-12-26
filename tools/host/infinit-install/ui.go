package main

import (
	"bufio"
	"fmt"
	"io"
	"strings"
)

type Host struct {
	Get       func(url string) ([]byte, error)
	Read      func(path string) ([]byte, error)
	Disks     func() ([]Disk, error)
	WriteDisk func(path string, image []byte, unmount []string) error
	WriteTree func(dir string, files map[string][]byte) error
	Admin     func() bool
	Home      string
	Exists    func(path string) bool
}

func run(in io.Reader, out io.Writer, h Host) int {
	r := bufio.NewReader(in)
	say := func(s string) { fmt.Fprintln(out, s) }
	ask := func(s string) (string, bool) {
		say(s)
		line, err := r.ReadString('\n')
		if err != nil && strings.TrimSpace(line) == "" {
			say("Stopped. Nothing was written.")
			return "", false
		}
		return strings.TrimSpace(line), true
	}
	say("Infinit OS installer")
	say("You are booted in another system. This program leaves that system alone.")
	say("A disk is erased only when you name it and type YES.")
	say("")
	say("1  Install infinit OS onto a USB stick or another disk")
	say("2  Install infinitmart into a folder")
	say("3  Quit")
	choice, ok := ask("Type 1, 2, or 3.")
	if !ok {
		return 1
	}
	switch choice {
	case "1":
		return installOS(ask, say, h)
	case "2":
		return installMart(ask, say, h)
	case "3", "q", "quit":
		say("Quit. Nothing was written.")
		return 0
	default:
		say("Type 1, 2, or 3. Nothing was written.")
		return 1
	}
}

func installOS(ask func(string) (string, bool), say func(string), h Host) int {
	say("")
	say("The boot image replaces the whole disk you name. Other disks are not opened.")
	say("The ISO is not written to a stick. The data image is not written onto the boot disk.")
	say("github   release " + relName + ", checked against the published SHA256")
	say("url      an address you type")
	say("file     a boot image already on this computer")
	src, ok := ask("Where should I get the boot image?")
	if !ok {
		return 1
	}
	src = strings.ToLower(src)
	var bootURLChosen, bootFile string
	switch src {
	case "github":
		bootURLChosen = bootURL
	case "url":
		bootURLChosen, ok = ask("Type the address of the boot image.")
		if !ok {
			return 1
		}
		if !httpish(bootURLChosen) {
			say("The address needs to start with http:// or https://. Nothing was written.")
			return 1
		}
	case "file":
		bootFile, ok = ask("Type the path of the boot image.")
		if !ok {
			return 1
		}
		if strings.TrimSpace(bootFile) == "" {
			say("Type a path. Nothing was written.")
			return 1
		}
	default:
		say("Type github, url, or file. Nothing was written.")
		return 1
	}
	disks, err := h.Disks()
	if err != nil {
		say("I could not read the disk list. Nothing was written.")
		say(err.Error())
		return 1
	}
	say("")
	var choices []Disk
	var running string
	for _, d := range disks {
		if d.Running {
			running = d.Path
			continue
		}
		choices = append(choices, d)
	}
	if running != "" {
		say("The system you are using is " + running + ". I will not erase it.")
	}
	if len(choices) == 0 {
		say("I do not see a USB stick or a spare disk. Plug in a stick and run this again.")
		say("Nothing was written.")
		return 1
	}
	say("Disks you can choose. Choosing one erases that whole disk.")
	for i, d := range choices {
		kind := "disk"
		if d.Removable {
			kind = "removable"
		}
		say(fmt.Sprintf("  %d  %s  %s  %s", i+1, d.Path, humanSize(d.Size), kind))
		for _, p := range d.Parts {
			extra := ""
			if p.Mount != "" {
				extra = "  mounted at " + p.Mount
			}
			say(fmt.Sprintf("       %s%s", p.Name, extra))
		}
	}
	say("A removable disk needs YES only.")
	say("A disk that already has partitions also needs the words " + phrase + ".")
	picked, ok := ask("Type a number, or a disk name.")
	if !ok {
		return 1
	}
	disk, _, err := chooseDisk(choices, picked)
	if err != nil {
		say(err.Error())
		say("Nothing was written.")
		return 1
	}
	var mounts []string
	for _, p := range disk.Parts {
		if p.Mount == "" {
			continue
		}
		if protectedMount(p.Mount) {
			say("That disk is in use by this system (" + p.Mount + "). I will not unmount it.")
			say("Nothing was written.")
			return 1
		}
		mounts = append(mounts, p.Mount)
	}
	unmount := false
	if len(mounts) > 0 {
		say("These folders are using that disk:")
		for _, m := range mounts {
			say("  " + m)
		}
		word, ok := ask("Type UNMOUNT to unmount only those folders, or type stop.")
		if !ok || !strings.EqualFold(word, "UNMOUNT") {
			say("Stopped. Nothing was written.")
			return 1
		}
		unmount = true
	}
	say("")
	say("The data image is a second disk. It is never written onto the boot disk.")
	say("Type no to skip it, or type a disk name.")
	dataAns, ok := ask("Write the data image to a second disk?")
	if !ok {
		return 1
	}
	var dataDisk Disk
	var dataMounts []string
	writeData := false
	if !strings.EqualFold(dataAns, "no") && dataAns != "" {
		dataDisk, _, err = chooseDisk(choices, dataAns)
		if err != nil {
			say(err.Error())
			say("Nothing was written.")
			return 1
		}
		if dataDisk.Path == disk.Path {
			say("The data image stays off the boot disk. Nothing was written.")
			return 1
		}
		for _, p := range dataDisk.Parts {
			if p.Mount != "" && protectedMount(p.Mount) {
				say("That data disk is in use by this system. Nothing was written.")
				return 1
			}
			if p.Mount != "" {
				dataMounts = append(dataMounts, p.Mount)
			}
		}
		if len(dataMounts) > 0 {
			word, ok := ask("Type UNMOUNT to unmount the data disk folders, or type stop.")
			if !ok || !strings.EqualFold(word, "UNMOUNT") {
				say("Stopped. Nothing was written.")
				return 1
			}
		}
		writeData = true
	}
	say("")
	say("Plan")
	if src == "github" {
		say("  Download " + bootURL)
		say("  Check SHA256 " + bootSum)
	} else if src == "url" {
		say("  Download " + bootURLChosen)
		say("  Show you the SHA256 before writing")
	} else {
		say("  Read " + bootFile)
		say("  Show you the SHA256 before writing")
	}
	say("  Write the boot image onto " + disk.Path + ". That whole disk is erased.")
	if unmount {
		say("  Unmount only: " + strings.Join(mounts, ", "))
	}
	if writeData {
		say("  Write the data image onto " + dataDisk.Path + ".")
	} else {
		say("  Do not write a data image.")
	}
	if running != "" {
		say("  Leave " + running + " as it is.")
	}
	say("  Do not write the ISO.")
	word, ok := ask("Type YES to do this.")
	if !ok || word != "YES" {
		say("Stopped. Nothing was written.")
		return 1
	}
	if !h.Admin() {
		say("Writing a disk needs an administrator. Nothing was written.")
		say("On Linux, run this again with sudo. On Windows, choose Run as administrator.")
		return 1
	}
	bootBytes, err := loadBoot(h, src, bootURLChosen, bootFile)
	if err != nil {
		say(err.Error())
		say("Nothing was written.")
		return 1
	}
	if src == "github" {
		if err := checkOfficialBoot(bootBytes); err != nil {
			say(err.Error())
			say("Nothing was written.")
			return 1
		}
		say("The download matches the published " + relName + " boot image.")
	} else {
		if err := checkUserBoot(bootFile+bootURLChosen, bootBytes); err != nil {
			say(err.Error())
			say("Nothing was written.")
			return 1
		}
		got := sha256hex(bootBytes)
		say("SHA256 " + got)
		if got == bootSum && len(bootBytes) == bootSize {
			say("This is the published " + relName + " boot image.")
		} else {
			say("This is not the published " + relName + " boot image.")
			say("Published SHA256 " + bootSum)
			again, ok := ask("Type YES to write this file anyway.")
			if !ok || again != "YES" {
				say("Stopped. Nothing was written.")
				return 1
			}
		}
	}
	var dataBytes []byte
	if src == "github" {
		if sums, err := h.Get(sumURL); err != nil {
			say("The checksum list did not download. The boot image matched the checksum in this installer.")
		} else if err := checkSumsFile(string(sums)); err != nil {
			say(err.Error())
			say("Nothing was written.")
			return 1
		}
	}
	if writeData {
		if src != "github" {
			say("A custom boot image does not choose the data image for you.")
			say("Nothing was written. Use github for the pair, or skip the data disk.")
			return 1
		}
		dataBytes, err = h.Get(dataURL)
		if err != nil {
			say("Could not download the data image. The boot disk was not written.")
			return 1
		}
		if err := checkOfficialData(dataBytes); err != nil {
			say(err.Error())
			say("Nothing was written.")
			return 1
		}
	}
	var um []string
	if unmount {
		um = mounts
	}
	if err := h.WriteDisk(disk.Path, bootBytes, um); err != nil {
		say(err.Error())
		say("The boot disk was not finished.")
		return 1
	}
	say("The boot image is on " + disk.Path + ".")
	if writeData {
		if err := h.WriteDisk(dataDisk.Path, dataBytes, dataMounts); err != nil {
			say(err.Error())
			say("The boot disk was written. The data disk was not.")
			return 1
		}
		say("The data image is on " + dataDisk.Path + ". Attach it as the second disk.")
	} else {
		say("The boot disk alone reaches a shell. Login is root / root.")
	}
	say("Other disks were left as they are.")
	return 0
}

func loadBoot(h Host, src, url, file string) ([]byte, error) {
	switch src {
	case "github":
		return h.Get(bootURL)
	case "url":
		return h.Get(url)
	case "file":
		return h.Read(file)
	default:
		return nil, fmtErr("unknown source")
	}
}

type strErr string

func (e strErr) Error() string { return string(e) }

func fmtErr(s string) error { return strErr(s) }

func installMart(ask func(string) (string, bool), say func(string), h Host) int {
	say("")
	say("infinitmart is a folder of catalog files. No disk is changed.")
	say("github   the infinitmart files on GitHub")
	say("url      an address you type for one file, or a folder address ending in /")
	say("file     a folder already on this computer that holds public/manifest")
	src, ok := ask("Where should I get infinitmart?")
	if !ok {
		return 1
	}
	src = strings.ToLower(src)
	var base, oneURL, folder string
	switch src {
	case "github":
		base = martRoot
	case "url":
		oneURL, ok = ask("Type the address. A folder address ends with /.")
		if !ok {
			return 1
		}
		if !httpish(oneURL) {
			say("The address needs to start with http:// or https://. Nothing was written.")
			return 1
		}
		if strings.HasSuffix(oneURL, "/") {
			base = oneURL
		}
	case "file":
		folder, ok = ask("Type the folder that contains public/manifest.")
		if !ok {
			return 1
		}
	default:
		say("Type github, url, or file. Nothing was written.")
		return 1
	}
	home := strings.TrimRight(h.Home, `\/`)
	suggest := home + "/infinitmart"
	say("Suggested folder: " + suggest)
	dest, ok := ask("Type home to use that folder, or type a path.")
	if !ok {
		return 1
	}
	if strings.EqualFold(dest, "home") {
		dest = suggest
	}
	if strings.TrimSpace(dest) == "" || isBannedDir(dest) {
		say("That folder is part of the system you are using. Pick a new folder, such as the suggested one.")
		say("Nothing was written.")
		return 1
	}
	var items []MartItem
	var readme []byte
	if folder != "" {
		text, err := h.Read(slashPath(folder) + "/public/manifest")
		if err != nil {
			say("I could not read public/manifest in that folder. Nothing was written.")
			return 1
		}
		items, err = parseManifest(string(text))
		if err != nil {
			say(err.Error())
			say("Nothing was written.")
			return 1
		}
		if b, err := h.Read(slashJoin(folder, "README.md")); err == nil {
			readme = b
		}
	} else if base != "" {
		text, err := h.Get(base + "public/manifest")
		if err != nil {
			say("I could not download the manifest. Nothing was written.")
			return 1
		}
		items, err = parseManifest(string(text))
		if err != nil {
			say(err.Error())
			say("Nothing was written.")
			return 1
		}
		readme, _ = h.Get(base + "README.md")
	} else {
		single, err := h.Get(oneURL)
		if err != nil {
			say("I could not download that address. Nothing was written.")
			return 1
		}
		singleName := oneURL[strings.LastIndex(oneURL, "/")+1:]
		if !goodLeaf(singleName) {
			say("Type an address that ends with a file name. Nothing was written.")
			return 1
		}
		say(fmt.Sprintf("%s is %d bytes. SHA256 %s", singleName, len(single), sha256hex(single)))
		word, ok := ask("Type YES to save that one file.")
		if !ok || word != "YES" {
			say("Stopped. Nothing was written.")
			return 1
		}
		files := map[string][]byte{singleName: single}
		if err := h.WriteTree(dest, files); err != nil {
			say(err.Error())
			return 1
		}
		say("Saved " + singleName + " in " + dest + ".")
		say("No disk was changed.")
		return 0
	}
	say("Catalog:")
	for _, it := range items {
		say(fmt.Sprintf("  %s  %d bytes", it.Name, it.Size))
	}
	pick, ok := ask("Type all, or type the file names to install.")
	if !ok {
		return 1
	}
	chosen, err := selectItems(items, pick)
	if err != nil {
		say(err.Error())
		say("Nothing was written.")
		return 1
	}
	say("")
	say("Plan")
	say("  Folder " + dest)
	if readme != nil {
		say("  README.md")
	}
	say("  public/manifest")
	var replacing []string
	for _, it := range chosen {
		say("  " + it.Rel)
		if h.Exists != nil && h.Exists(slashJoin(dest, it.Rel)) {
			replacing = append(replacing, it.Rel)
		}
	}
	for _, name := range replacing {
		say("  Replace " + name)
	}
	say("  No disk is changed.")
	word, ok := ask("Type YES to do this.")
	if !ok || word != "YES" {
		say("Stopped. Nothing was written.")
		return 1
	}
	files := map[string][]byte{}
	if readme != nil {
		files["README.md"] = readme
	}
	var lines []string
	for _, it := range chosen {
		var body []byte
		var err error
		if folder != "" {
			body, err = h.Read(slashJoin(folder, it.Rel))
		} else {
			body, err = h.Get(base + it.Rel)
		}
		if err != nil {
			say("Could not read " + it.Name + ". Nothing else was written.")
			return 1
		}
		if int64(len(body)) != it.Size {
			say(fmt.Sprintf("%s is %d bytes. The manifest says %d. Nothing was written.", it.Name, len(body), it.Size))
			return 1
		}
		files[it.Rel] = body
		lines = append(lines, fmt.Sprintf("%s %d\n", it.Name, len(body)))
	}
	var man string
	for _, line := range lines {
		man += line
	}
	files["public/manifest"] = []byte(man)
	if err := h.WriteTree(dest, files); err != nil {
		say(err.Error())
		say("The folder was not finished.")
		return 1
	}
	say("infinitmart is in " + dest + ".")
	say("public/manifest lists the files that were installed.")
	say("No disk was changed.")
	return 0
}

func slashJoin(dir, rel string) string {
	return strings.TrimRight(slashPath(dir), "/") + "/" + rel
}

func humanSize(n uint64) string {
	if n == 0 {
		return "size unknown"
	}
	const mb = 1024 * 1024
	const gb = 1024 * 1024 * 1024
	if n >= gb {
		return fmt.Sprintf("%d GB", n/gb)
	}
	if n >= mb {
		return fmt.Sprintf("%d MB", n/mb)
	}
	return fmt.Sprintf("%d bytes", n)
}
