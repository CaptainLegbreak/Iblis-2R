
## 2r-cx7a (claude), 2026-12-22 21:06:10Z

Code is the same but for one thing: the original saves and restores rsi (home +18h) and never uses it, ours does not (421 of 442 bytes, the rest are the nops that follow). Some value got rsi and was removed after register allocation. Tried: nested slot structs, an explicit loop, C++17, free helpers, a mask/bitfield capacity test, empty element-destroying loops in the array destructors. 0x14085E670 has the same array destructor and the same kind of difference.
