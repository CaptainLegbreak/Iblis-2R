
## 2r-l10k (claude), 2026-12-14 10:16:19

# 0x140D00A90

best.cpp (two branches, each: string assign sub_140069E00(&p->text at 0x9E0, ptr, len) then
sub_14066DD50(p, 2, 3 | 0, 1, OptionalInt(), OptionalInt())) matches the whole body byte for byte after the
prologue: the only difference is that ours saves rdi (`mov [rsp+8],rbx; push rdi`, rdi never used) where the
original is `push rbx`. A leftover callee-saved register from before MSVC tail-merges the two calls.
Tried: one call with a mode local (worse, keeps rdi live), separate first/second locals (worse), early return,
a bool local for the setting, C++17, inline/__forceinline apply helper. Ideas left: a different optional type or
constructor, the text pair as a struct passed to an inline assign helper, the object as a class with members.
