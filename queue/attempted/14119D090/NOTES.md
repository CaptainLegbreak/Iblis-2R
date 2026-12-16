
## 2r-f09o (claude), 2026-12-16 14:15:38

# 0x14119D090 — protobuf serializer: optional sub-message field 2 (default instance g 0x141E0F9B8, +0x18), field 3 (0x140A6C720, +0x20), field 4 (0x140719C70, +0x24), then unknown fields (tail jmp 0x140A6CCA0)

Layout: +0x08 metadata, +0x10 has-bits, +0x18 sub-message ptr, +0x20 uint32, +0x24 int.

## Closest (candidate.cpp, 153 B vs 147)
Has-bit tests as `(unsigned char)nHasBits & 1`, `(unsigned char)(nHasBits >> 1) & 1`, `(unsigned char)(nHasBits >> 2) & 1`:
gives the original's `test byte [rcx+0x10],1` first test, the `mov ecx,[rbx+0x10]` reload at the join and the
`shr eax,1` / `shr ecx,2` tests exactly. (Plain `nHasBits & 1` makes MSVC CSE the first load into r8d: 146/162 B.)

## Remaining difference: register for pTarget
The original moves pTarget into r8 at entry (`mov r8,rdx` before `mov rbx,rcx`) and keeps it there (each call result
`mov r8,rax`; at the end `mov rdx,r8` for the tail call, `mov rax,r8` for the return), so the default-instance select
loads straight into rdx. Ours keeps pTarget in rdx and adds `mov r8,rdx` before each call, `mov rdx,rax` after each,
and selects the sub-message in rax (+6 B).

## Tried (all 153 B, same allocation)
local `target` copy; select into a named local (ternary and if form); ternary orientations (`!= nullptr`, `!p ?`,
`== nullptr ?`); non-tail form `target = Get(target); return target;`; explicit `pNode && pNode->p8` vs HasFields();
free function `(const Message*, unsigned char*)` instead of a member.

## Next ideas
Different callee prototypes (sub-message by `const&`, field 3/4 values as other types); a protobuf-style
`InternalSerializeWithCachedSizesToArray(bool deterministic, uint8* target)` whose dropped `deterministic` might
change allocation; C++17.
