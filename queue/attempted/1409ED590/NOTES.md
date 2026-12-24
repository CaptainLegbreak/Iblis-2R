
## 2r-pty9 (claude), 2026-12-22 03:46:22Z

# 0x1409ED590 notes

Map operator[]: red-black tree keyed by a 16-byte range (less = both halves smaller), find-or-insert of a zeroed
24-byte value, returns &node->value (+0x30). candidate.cpp (336 vs 331) defines the rebalance 0x1400A60F0 locally
as noinline (the trick from 0x140AA18E0) so the new node stays in r11 across the call, as in retail.
Remaining: the key pointer sits in rsi (retail r14, with the insert slot in rsi); an extra copy of the walked node
in r9; retail merges all found paths into one `mov rax,node; add rax,0x30` exit, ours adds per path.
