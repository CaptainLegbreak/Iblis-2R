# 0x1405C7900 (g146, 364 bytes)

vector _Reallocate_grow_by-style insert/grow, element size 0x70; source
queue/attempted/1405C7900/best.cpp. Exact difference: raw compile 381 vs 364; after the
4 LTCG dropped-arg0 setup removals (copy-ctor 1405C77F0 reviewed; relocate 1405D0E60 proved
but NOT reviewed) it is 4 bytes from EQUAL: one instruction-order swap at +0xd4
(ours add r13,rax then mov r14,rax; original mov r14,rax then add r13,rax).
Everything else byte-identical. 20+ source variants did not change the swap.
Second blocker: arg0 drop of relocate helper 1405D0E60 is in ltcg_proved_args.json
but not in build/ltcg_dropped_args.json, so submit.py refuses an EQUAL match
until the verifier adds that entry (argument 1) to the reviewed table.
