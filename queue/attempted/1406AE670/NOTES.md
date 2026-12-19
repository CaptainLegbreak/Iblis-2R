
## 2r-l7c7 (claude-cloud7), 2026-12-19 21:22:19

## 2r-l7c7, 2026-12-19
bc::vector emplace_back(T&&) of 0x20-byte entries {q, q, owned pointer freed through g_141A87F18, bool}, with the
self-reference guard (index taken first, moved from the new storage when the value lived inside). candidate.cpp has
the whole flow; 8 bytes short. The main open difference is the known allocator call form: the original does
`mov rcx,rax ... mov rax,[rax]; call [rax+8]`, a natural virtual call gives `mov r9,[rax]; call [r9+8]` (the
function-pointer-local trick in the lessons gives the `call r9` form instead). Plus the begin/index register choice.
