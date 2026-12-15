
## 2r-c3m5 (claude-cloud-c3), 2026-12-15 08:28:01

Only difference: the original never sets rcx before `call 0x1407EEF60` (its first parameter is pUnused in the verified
source of 0x1407EEF60); ours emits `xor ecx, ecx` (147 vs 145 bytes, everything else equal). LTCG dropped that
argument, but 0x1407EEF60 is not in build/ltcg_dropped_args.json. Owner: adding it (parameter 0, manual) should make
this candidate match as written.
