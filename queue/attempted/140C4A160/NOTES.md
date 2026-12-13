
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:17:55

Three-way compare of a key (0x18/0x1C/0x20, u32) against a 0x98-byte version slot (u64 at 0, u32 at 0xC, u32 at 8)
at owner+0x1E188, returning 0 less / 1 equal / 2 greater, 0 when slot+0x90 is false. Best 96/101 B.
The original keeps the result in eax, a zero in r9, re-zeroes eax before each stage, and re-compares the values
(`cmp; jb ret; setne al; inc eax; cmp; jne ret`), with the last stage as `jae; mov eax,r9d; ret; setne r9b; lea eax,[r9+1]`.
Tried: early return on result != 1, nested ifs, value re-compare after each helper call, template/enum helpers,
`(a>b)+1`, explicit result variable in the helper. The value re-compare shape (candidate here) is the closest.
