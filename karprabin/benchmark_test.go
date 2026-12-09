package karprabin_test

import (
	"testing"

	"string_algorithms/karprabin"
)

var benchmarkPositions []int
var benchmarkError error

func BenchmarkFindAll(b *testing.B) {
	for _, tc := range loadExactCases(b) {
		b.Run(tc.Name, func(b *testing.B) {
			// Check correctness before timing the complete search.
			checkMatch(b, tc)
			b.ReportAllocs()
			for b.Loop() {
				benchmarkPositions, benchmarkError = karprabin.FindAll(tc.Text, tc.Pattern)
			}
			if benchmarkError != nil {
				b.Fatal(benchmarkError)
			}
		})
	}
}
