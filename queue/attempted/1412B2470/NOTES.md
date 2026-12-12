
## 2r-w2zu (claude), 2026-12-12 21:46:32

Logger wrapper family (all 46 B, same shape; 0x1412B1270, 1412B2170, 1412B21A0, 1412B2470, 1412B63B0, 1412B63E0, 1412B6410):
`g_0000000141EBC5B8->Slot5(nHash, nLevel, nArg, a, b)` with constant hash/level, wrapper's three params forwarded.
Ours always hoists the global load first (`mov rax,[g]; ...; mov rcx,rax; mov r10,[rax]; call [r10+0x28]`, 50 bytes).
The original stores r8 to [rsp+0x28], moves ecx to r9d, and only then loads the global straight into rcx
(`mov rax,[rcx]; call [rax+0x28]`, 46 bytes).
Tried without change: local pointer, `volatile` global, variadic Write with const char*, explicit vtable struct with a
function-pointer slot, an inline LOG helper, bool return passed through, unsigned int param widened to u64, C++17.
Untried ideas: a template/lambda origin; the global as a member of a struct; LTCG scheduling may be the cause.
