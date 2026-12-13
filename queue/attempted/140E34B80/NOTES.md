
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:54:15

# 0x140E34B80 (lane 3, 2r-djd1)

Adaptive frequency rescale: nPeriod(+0x8BC) = 0x400; aFrequency[sym] += 0x2D5; then over 300 symbols move each
frequency into a running sum, reset it to 1, and move aAverage[i] (+0x40A) halfway to the sum; tail call
sub_140E33D50. candidate.cpp is 6 bytes off: the original makes the constant 1 (stored and used as the loop stride)
with `lea r11d,[r8+1]` from the zero sum register plus a 2-byte nop; ours uses `mov r11d,1`. Everything else is
equal (nPeriod stored first, the loop based on a `pFrequency` local so rax walks aFrequency).
Tried: unsigned sum, unsigned/64-bit counter, `!=` loop test, declaration order, a named `nInitial = 1` local,
`nSum += pFrequency[i]` directly. See docs/MATCHING_LESSONS.md on constants derived from a zero register.
