
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:00:12Z

# 0x1408F6500 (2r-l7c7, 2026-12-21)

Finds the group whose name hash (case-sensitive FNV-1a, 0x140279320) equals *pGroupHash, then the entry whose lower-case name hash (0x1400C5D90) equals *pEntryHash and whose id equals nId; evaluates it through the handler table at 0x1418DF1C0 (0x68-byte records, function at +0) and passes the result to 0x140DA6E90. Returns whether one fired. The logic in candidate.cpp is complete.

Two blockers:
1. 0x140DA6E90 (middleware, one call site, this one) is called without rdx, r8 or the stack slot [rsp+0x20] being set: arguments 1, 2 and 4 (0-based) are dropped by LTCG. There is no entry for it in build/ltcg_dropped_args.json. With a local test entry the length is 522 against 529.
2. Register allocation: the original pushes rdi/r12/r13/r15, keeps ppSet on the stack and reloads it, and keeps the entry id in ebp; ours caches ppSet in a register and pushes rbx. Loading the id into a local made it worse.
