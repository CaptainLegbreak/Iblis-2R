
## 2r-cl07 (claude), 2026-12-21 04:00:26Z

0x1400579D0: dynamic initialiser setting the global 3x3 float matrix at 0x142621E50 to the identity (GS + EH frame):
three calls to the vector ctor 0x1403264A0 (returns this), a 3-row zero loop kept as a loop (qword at x, dword at z
per row), 1.0f on the diagonal, then a 36-byte copy (two movaps + one dword) into the global. Plain per-field zeroing
gets folded into straight stores; `r[i] = Vec3{}` goes through a temporary. Neither keeps the loop.
