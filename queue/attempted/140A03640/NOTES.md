
## 2r-8hpw (claude), 2026-12-12 21:58:49

# Three-way compare of two 32-bit values by magnitude, then by full value

`ma = a & 0x7FFFFFFF; mb = b & 0x7FFFFFFF; if (ma != mb) return cmp(ma, mb); return cmp(a, b);` with an unsigned
three-way compare (1 / 0 / -1), the sign-magnitude order of float bit patterns.

Closest (candidate.cpp): an inline `Compare(unsigned, unsigned)` used twice. Its loads and masks match the original
(a in r8d, b in r9d, the masked copies in eax/ecx), but MSVC merges the two compares into one `jbe` and returns -1 with
`sbb eax,eax`; the original keeps a separate `jbe` on the magnitude path, then `ja 1; jae 0; mov eax,-1` on the
full compare, sharing the `jae` block (48 bytes; ours 38).

Tried: helper bodies `> / <`, `> / >=`, `== first`, `< first`, nested ternary; the two-path code written out with
if/else or a ternary for the magnitude part; one compare on values swapped in when the magnitudes are equal (cmov).
