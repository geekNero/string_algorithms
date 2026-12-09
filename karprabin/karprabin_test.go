package karprabin_test

import (
	"encoding/json"
	"errors"
	"os"
	"slices"
	"testing"

	"string_algorithms/karprabin"
)

type matchCase struct {
	Name     string `json:"name"`
	Text     string `json:"text"`
	Pattern  string `json:"pattern"`
	Expected []int  `json:"expected"`
}

func loadExactCases(tb testing.TB) []matchCase {
	tb.Helper()
	data, err := os.ReadFile("../testdata/exact_matching.json")
	if err != nil {
		tb.Fatal(err)
	}
	var cases []matchCase
	if err := json.Unmarshal(data, &cases); err != nil {
		tb.Fatal(err)
	}
	if len(cases) == 0 {
		tb.Fatal("exact matching fixtures must contain at least one case")
	}
	return cases
}

func checkMatch(tb testing.TB, tc matchCase) {
	tb.Helper()
	got, err := karprabin.FindAll(tc.Text, tc.Pattern)
	if err != nil {
		tb.Fatal(err)
	}
	if got == nil || !slices.Equal(got, tc.Expected) {
		tb.Fatalf("got %v, want non-nil %v", got, tc.Expected)
	}
}

func TestFindAll(t *testing.T) {
	for _, tc := range loadExactCases(t) {
		t.Run(tc.Name, func(t *testing.T) { checkMatch(t, tc) })
	}
}

func TestFindAllEmptyPattern(t *testing.T) {
	for _, text := range []string{"", "banana"} {
		if _, err := karprabin.FindAll(text, ""); !errors.Is(err, karprabin.ErrEmptyPattern) {
			t.Fatalf("FindAll(%q, empty pattern): got %v, want ErrEmptyPattern", text, err)
		}
	}
}

func TestFindAllBytes(t *testing.T) {
	for _, tc := range []matchCase{
		{"clrs", "3141592653589793", "26", []int{6}},
		{"whitespace", "a \t a \t", " \t", []int{1, 5}},
		{"binary", "\x00\xff\x00\xff\x00", "\xff\x00", []int{1, 3}},
	} {
		t.Run(tc.Name, func(t *testing.T) { checkMatch(t, tc) })
	}
}

func TestFindAllHashCollision(t *testing.T) {
	// In base 256, these first four bytes encode 1_000_000_007, so their
	// hash is zero modulo our prime, just like the four zero bytes after them.
	// Only the actual zero-byte pattern should be returned, at offset 4.
	checkMatch(t, matchCase{
		Text:     "\x3b\x9a\xca\x07\x00\x00\x00\x00",
		Pattern:  "\x00\x00\x00\x00",
		Expected: []int{4},
	})
}
