package main

import (
	"fmt"

	"string_algorithms/karprabin"
)

func main() {
	// The numeric example from CLRS exercise 32.2-1, followed by overlapping
	// matches to demonstrate that the search also works with letters.
	for _, example := range []struct{ text, pattern string }{
		{"3141592653589793", "26"},
		{"banana", "ana"},
	} {
		fmt.Printf("Text: %q\nPattern: %q\n", example.text, example.pattern)
		positions, err := karprabin.FindAll(example.text, example.pattern)
		if err != nil {
			fmt.Println("Search error:", err)
			return
		}
		fmt.Println("Match byte offsets:", positions)
		for _, start := range positions {
			fmt.Printf("  byte %d: %q\n", start, example.text[start:start+len(example.pattern)])
		}
		fmt.Println()
	}
}
