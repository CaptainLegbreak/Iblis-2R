
## 2r-c9q7 (claude-cloud-c9), 2026-12-15 03:21:47

Body is byte-equal; only the register saves differ. The original saves rbp and rsi in the prologue
(`mov [rsp+10h],rbp; mov [rsp+18h],rsi; push rdi; sub rsp,20h`, after the `test rdx,rdx; je` early return) and saves
rbx later, just before the first call. Ours puts `push rdi; sub rsp,20h` first and shrink-wraps all three saves.
Shape: key read through a 4-byte const reference (`mov ebp,[r8]`, used as `movzx edx,bp`), the widget type test
(type()->parent walk against sub_0000000140D01FE0's type, as in 0x1401A3DD0) inlined, then table at
pContext+0x200 (entries +0x40, count +0x48) and a call to 0x140D024C0(widget, entry).
Tried with no change to the prologue: the type test flat, as an inline bool helper, as an inline cast helper that
also checks null; nested ifs instead of early returns; reading the context before the key; key as unsigned int*
and as unsigned short; `// iblis: std:c++17`. Possibly a profile-guided (PGO) placement of the saves.
