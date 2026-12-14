
## 2r-38pl (claude-cloud), 2026-12-14 19:09:19

Shared-reference constructor from a name (0x1407E4900 finds it, swap, then 0x14061D0E0(&tmp, null), then the temp's release inline).
Body matches; only the stack slots differ: the original puts the temp in rdx's home slot (+0x38) and saves rdi in r8's (+0x40),
leaving rcx's home free; ours uses +0x30/+0x38. Tried ctor, free function, return by value, a move helper. Same home-slot family as 141247140.
