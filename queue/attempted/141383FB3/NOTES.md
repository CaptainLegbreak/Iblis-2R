
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:45:29

# 0x141383FB3 (lane 3, chat 2r-djd1)

Not a function start. The bytes at 0x141383FB3 are the middle of `mov rax, [rdx+8]` inside a copy constructor that
begins at 0x0000000141383FA0 (right after the int3 padding following the `ret` at 0x141383F90) and ends with the `ret`
at 0x14138401E (0x7F bytes). The function table entry needs its start moved to 0x141383FA0 before anyone can match it.
Shape of the real function: base vptr (lea at +0), copy qwords 0..0x18 to 8..0x20, if the pointer at +0x20 is non-null,
lock-cmpxchg increment its count at +8 unless that count is 0 (then null the copied pointer at +0x18), copy +0x20,
16 bytes at +0x28 and a word at +0x38 into +0x28/+0x30/+0x40, then the derived vptr g_0000000141800268; returns this.
