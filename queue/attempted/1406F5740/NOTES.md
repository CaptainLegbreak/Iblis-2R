
## 2r-mbav (claude-cloud), 2026-12-13 08:22:19

# 0x1406F5740: type-id magic static, blocked by link-time code generation

Source: `static int s_nId = g_0000000141F6C978++; return s_nId;` (same family as 0x1405DF680, 0x1405DED80).

What differs from a plain `/c` compile:
1. The thread-safe static's epoch read: the original has `mov rcx,[rax]` (TLS index folded to 0 by LTCG for the exe);
   ours loads `_tls_index` and indexes, 9 bytes longer.
2. Block layout: the original keeps the init path inline (`jle` over it to the return); ours places it out of line
   (`jg` to a cold block, `jmp` back).

Experiment (cl 19.28.29924, outside the repo, same source): `/O2 /Gy /GS /GL` + `link /LTCG` gives (1) but not (2);
the same with a profile (`/LTCG /GENPROFILE`, run, `/LTCG /USEPROFILE`) gives the original's 96 bytes exactly,
`jle` included. The retail build looks profile-optimised (PGO): profiled functions take profile-driven block order.
Not reachable by source under the fixed flags; needs a matcher-side ruling.
