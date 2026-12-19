
## 2r-5d28 (claude), 2026-12-19 23:33:36

# 1402C98B0 create an object of a type for a game

best.cpp is 570 vs 571 bytes. The object, its seed (game seed rolled, then 0x29A high word rolled) and both kinds of
extra data come out in the original order. Without `#pragma function(memset)` our compiler drops the first zero store
after each memset; with it they stay. Left: the original zeroes the int fields from a fresh `xor eax, eax` while ours
reuses the pointer-zero register (r15d), and the id counter uses rax where ours uses rcx. Tried ints set in the body,
value-initialized members, unsigned and float field types.
