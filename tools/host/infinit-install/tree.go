package main

import (
	"fmt"
	"os"
	"path/filepath"
	"strings"
)

func writeTree(dir string, files map[string][]byte) error {
	if isBannedDir(dir) {
		return fmt.Errorf("that folder is part of the system you are using")
	}
	for rel, body := range files {
		if strings.Contains(rel, "..") || strings.HasPrefix(rel, "/") || strings.Contains(rel, "\\") {
			return fmt.Errorf("bad file name")
		}
		path := filepath.Join(dir, filepath.FromSlash(rel))
		if err := os.MkdirAll(filepath.Dir(path), 0755); err != nil {
			return err
		}
		if err := os.WriteFile(path, body, 0644); err != nil {
			return err
		}
	}
	return nil
}

func fileExists(path string) bool {
	_, err := os.Stat(path)
	return err == nil
}
