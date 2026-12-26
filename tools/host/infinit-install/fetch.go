package main

import (
	"fmt"
	"io"
	"net/http"
	"time"
)

func httpGet(url string) ([]byte, error) {
	if !httpish(url) {
		return nil, fmt.Errorf("only http and https addresses")
	}
	cli := &http.Client{Timeout: 3 * time.Minute}
	req, err := http.NewRequest(http.MethodGet, url, nil)
	if err != nil {
		return nil, err
	}
	req.Header.Set("User-Agent", "infinit-os-install")
	resp, err := cli.Do(req)
	if err != nil {
		return nil, err
	}
	defer resp.Body.Close()
	if resp.StatusCode != 200 {
		return nil, fmt.Errorf("download status %d", resp.StatusCode)
	}
	const max = 80 << 20
	if resp.ContentLength > max {
		return nil, fmt.Errorf("that file is larger than this installer will download")
	}
	b, err := io.ReadAll(io.LimitReader(resp.Body, max+1))
	if err != nil {
		return nil, err
	}
	if len(b) > max {
		return nil, fmt.Errorf("that file is larger than this installer will download")
	}
	return b, nil
}
