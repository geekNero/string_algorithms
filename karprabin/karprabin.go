// Package karprabin implements exact byte matching using the rolling-hash
// approach described in Introduction to Algorithms (CLRS).
package karprabin

import "errors"

// ErrEmptyPattern is returned when a search is given an empty pattern.
var ErrEmptyPattern = errors.New("pattern must not be empty")

// FindAll returns the starting byte offsets of all exact occurrences of pattern
// in text, in ascending order, including overlapping matches. An empty pattern
// returns ErrEmptyPattern. No matches returns an empty slice and no error.
// Hashing takes O(len(text) + len(pattern)) time; verifying hash hits can raise
// the worst-case time to O(len(text) * len(pattern)). Working space is O(1),
// excluding the returned positions.
func FindAll(text, pattern string) ([]int, error) {
	n, m := len(text), len(pattern)
	if m == 0 {
		return nil, ErrEmptyPattern
	}
	positions := make([]int, 0)
	if m > n {
		return positions, nil
	}

	// Base 256 represents all byte values. int64 keeps intermediate products
	// safe with this modulus, including on platforms with 32-bit ints.
	const base, modulus int64 = 256, 1_000_000_007
	var patternHash, windowHash int64
	highestPower := int64(1) // base^(m-1) modulo modulus
	for i := range m {
		patternHash = (patternHash*base + int64(pattern[i])) % modulus
		windowHash = (windowHash*base + int64(text[i])) % modulus
		if i < m-1 {
			highestPower = highestPower * base % modulus
		}
	}

	for start := 0; start <= n-m; start++ {
		// Hash equality is only a candidate: verify bytes to reject collisions.
		if patternHash == windowHash && text[start:start+m] == pattern {
			positions = append(positions, start)
		}
		if start < n-m {
			// Remove the leading byte, normalize the remainder, then shift and
			// append the incoming byte to obtain the next window's hash.
			windowHash = (windowHash - int64(text[start])*highestPower) % modulus
			if windowHash < 0 {
				windowHash += modulus
			}
			windowHash = (windowHash*base + int64(text[start+m])) % modulus
		}
	}
	return positions, nil
}
