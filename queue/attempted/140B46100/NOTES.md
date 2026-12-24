
## 2r-7a4c (claude), 2026-12-21 05:52:36Z

# 140B46100 — key-binding lookup in a Storm-style intrusive hash (tagged list ends), two keys

candidate.cpp: 287 bytes against 286. MapVirtualKeyW(vk, MAPVK_VK_TO_CHAR) names the import slot.
Key 1 = (WORD)char | modifiers << 22 | 1 << 21; key 2 = modifiers << 8 | vk; both are compared to the node's
hash (+0) and key (+0x28); values at +0x30/+0x34 go to the two out pointers.

Matches: the bucket math, the loop test (tag bit, then null) and the walk through the bucket's link offset.
Left:
- Head(): the original materialises IsEnd as 0/1 with branches, then `xor eax,eax; test ecx; cmove rax,rdx`
  (picks the head when not at the end); ours loads the head and `cmovne`s a zero register in, which costs a
  register (mask in r8 instead of r11).
- The original reads the bucket's link offset at the top of each loop pass, before the compares; ours reads it
  just before the step.
Tried: IsEnd as int, bool and if/return; Head with ?:, !IsEnd ? p : nullptr (296 bytes) and if/return (296);
a link pointer taken before the compares.
