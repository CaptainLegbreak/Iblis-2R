
## 2r-cl07 (claude), 2026-12-21 05:11:36Z

# 0x14023D220

Only the first part is ordinary code (null check, then a value at +0x14 rotated and xored with a
field of 0x141D68208, stored to a local that 0x14023D5E0 is handed). From +0x30 the bytes are
overlapping junk instructions (stack-pointer compares, jumps into the middle of instructions,
rdtsc, calls to odd addresses) that no C++ source compiles to. Not attempted beyond a stub.
