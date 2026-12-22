
## 2r-6yyw (claude), 2026-12-22 19:06:47Z

# 0x140F1C430 (2r-6yyw)

Fills a vec2 stream with per-quad corner UVs (6 vertices a quad, count / 6 quads).
Stride 8: loads 48 bytes of the pattern for the flip flag from g_00000001416CEE80
(2 x 16 floats), then if the data is 16-byte aligned streams 4 quads per iteration
(12 movntps) plus a remainder loop and sfence, otherwise movups per quad. Other strides:
scalar stores, one pattern per flag value ((1,1),(1,1),(0,0),(0,0),(1,0),(0,1) or
(1,0),(1,0),(0,1),(0,1),(1,1),(0,0)).

candidate.cpp has the same shape. Differences: ours zero-extends the flag once at
entry (movzx into r10d/r11d) and keeps the data pointer in r10; the original
zero-extends inside the stride-8 branch (movzx ecx, r8b; shl ecx, 4), tests r8b in the
scalar branch and keeps the pointer in rax, quads in r10d.
Note: the table has to be declared one-dimensional (float[32]); a float[2][16]
declaration is not recognised as having an address marker.
Tried: flag as bool, unsigned char, char; table as 1D, 2D struct, or a ternary.
