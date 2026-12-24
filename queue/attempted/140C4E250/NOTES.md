
## 2r-8hy5 (claude), 2026-12-22 11:27:37Z

# 140C4E250 (2r-8hy5)
Refresh a labelled toggle: source = +0x178 (none -> return); text view = source + ((+0x90E && +0x90F) ? 0x918 : 0x7A0) {text, length};
build a BlzString from it (ctor sub_14005CDB0), sub_140C94BB0(this + 0x168, &string), destroy it (capacity top-bit mask test, Free via
D2_GetAllocator), sub_140C4DE00(this); toggle = +0x180: +0x170 set -> toggle+0x57A = 0, sub_1405FE7B0; else = 1, sub_1405FE710.
best.cpp 231 vs 246. Left (the same family of differences as 1412AFFA0): the original has no ip2state nops after the calls,
shrink-wraps the rbx save after the source test, indexes `[rdx+rax]` (source base, offset index), and duplicates the cookie
epilogue in the first toggle branch. noexcept on the ctor and the setter removed one nop only.

## 2r-8osc (claude), 2026-12-23 03:55:55Z

Chat 2r-8osc. No EH in the original (__GSHandlerCheck only): leave eh:sc out. With the matched bodies of 0x1405FE710 and 0x1405FE7B0 in the unit everything else is equal.
Tried: member pointers, an offset, if instead of ?:, getters, SetText/SetToggle helpers, asmclimb (1300).
