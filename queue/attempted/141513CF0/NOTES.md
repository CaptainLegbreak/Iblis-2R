
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:10:02

Best 97 vs 99 B. Everything matches except the tail: the original zeroes eax separately for the store to
0x30 and loads `mov rax,rbx` last; ours reuses edi and loads rax earlier. Tried n30 as enum, unsigned,
long, volatile, short+short, bool+pad (98 B), an anonymous struct, a cast zero, and storing n30 first (95 B).
Looks like an LTCG scheduling choice; park unless a new idea comes up.
