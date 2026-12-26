package main

import (
	"fmt"
	"os"
	"path/filepath"
)

func main() {
	if len(os.Args) > 1 {
		switch os.Args[1] {
		case "--help", "-h", "help":
			fmt.Println("Infinit OS installer")
			fmt.Println("Run this while Windows or Linux is booted.")
			fmt.Println("It asks what to download and where to put it.")
			fmt.Println("The system you are using is not erased.")
			fmt.Println("A USB stick is the usual disk. Type YES before anything is written.")
			fmt.Println("infinitmart installs into a folder you name. No disk is changed.")
			os.Exit(0)
		default:
			fmt.Println("Run infinit-os-install with no arguments. It will ask what you want.")
			os.Exit(1)
		}
	}
	home, _ := os.UserHomeDir()
	h := Host{
		Get:       httpGet,
		Read:      os.ReadFile,
		Disks:     listDisks,
		WriteDisk: writeDisk,
		WriteTree: writeTree,
		Admin:     isAdmin,
		Home:      home,
		Exists: func(path string) bool {
			return fileExists(filepath.FromSlash(path))
		},
	}
	os.Exit(run(os.Stdin, os.Stdout, h))
}
