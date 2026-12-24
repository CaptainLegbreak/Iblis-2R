
## 2r-l40k (claude), 2026-12-24 02:40:43Z

# 0x14022B2E0 TEXT_BuildItemPropTextB (2r-l40k)

best.cpp is the whole function in D2R form (after Codex's TEXT_BuildItemPropTextB). What is left:

1. Dropped-argument request for build/ltcg_dropped_args.json: 0x000000014022DED0, argument 2 (r8). All 4 call sites
   (0x140218134, 0x14021971A, 0x14022B3CD, 0x14022B5E0) set rcx, rdx, r9b and the stack arguments but never r8.
   In this function r8 would be its own 5th argument (Codex's nArg3, passed on to SKILLDESC_BuildPropText), which is
   then never read either. Without the entry our build loads `mov r8d, [rsp+0x4f0]` before the call.
2. With that load gone, the only other difference seen is scheduling: the original stores the optional's flag
   (`mov byte ptr [rsp+0x68], r13b`) right after `lea rax, [rsp+0x60]`, ours just before the call. That may change
   once the r8 load is removed; I could not check it with the table entry in the combined pass.
3. The 7th argument of 0x14022DED0 is a 16-byte optional passed by value (caller copies it to a temp and passes the
   address; the other call sites copy the value only when the flag is set), so best.cpp passes it by value.
