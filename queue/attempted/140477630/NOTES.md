
## 2r-ai7z (claude), 2026-12-23 20:23:25Z

# 0x140477630: skill do function of `Nest`

candidate.cpp equals the original except for one repeated test, where the spawned monster is counted (ours 738 bytes, original 751).

Original:  `mov ecx,[rbx]; cmp ecx,1; jne B; ... test byte [rax+30h],2; je C; jmp skip; B: cmp ecx,1; jne; C: mov rax,[rbx+10h]; test ...`
It tests type and monster data for the flag, then again for the next use, and only partly joins the two. Ours joins them completely, so the second
`cmp ecx,1` and the reload of +0x10 are missing.

Best shape: `MONSTERS_CheckTypeFlag` as `return a && b && (flag & n)`. About 800 others tried: type getters, null checks, bool/int returns, `const&`,
union member, switch, data getters, C++17, early return against nested if. The missing piece is probably a helper that reads the type or the data
through a different inlined function than the check does.
