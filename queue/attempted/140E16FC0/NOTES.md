
## 2r-cl07 (claude), 2026-12-22 06:35:52Z

# 0x140E16FC0 notes (2r-cl07, Dec 22)

Layout builder: rounds the running offset up to the block alignment, appends a 48-byte entry (pack 4) for a header object, writes the header's relative offset to *ppHeader, then appends a second entry for the header's short array (count = source+0x18 * 4) and advances the offset by count * 2.

candidate.cpp gets every instruction except two things:
- The original zeroes each entry with three movups and then still writes the fields that stay zero (ppArray in the first entry; ppTarget and nType in the second) as explicit stores. Every form tried here (value-init, `= {}`, memset, placement new, a ctor with memset, a wrapper struct) has MSVC drop those redundant stores; per-member NSDMI keeps them but loses the movups. This looks like the inline helpers came from another module, with the zero stores surviving cross-module inlining.
- The align step compiles to `cmovne r11` instead of `lea rax; cmove rax,r10`.

0x140E188B0 (header 0x28, array at +0x20, count at +0x1C, short array) and 0x140E132B0 (header 0x10, int array, count = a*b) are the same helpers with other header types, and they fail the same way.
