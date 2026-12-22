# 0x1405C6CC0 (g146, 384 bytes)

vector _Reallocate_grow_by-style insert/grow, element size 0x6a0; source
queue/attempted/1405C6CC0/best.cpp. Exact difference: raw compile 390 vs 384; after the
4 LTCG dropped-arg0 setup removals (copy-ctor 1405C6B50 reviewed; relocate 1405D1380 proved
but NOT reviewed) it is 4 bytes from EQUAL: one instruction-order swap at +0xda
(ours add r13,rax then mov r14,rax; original mov r14,rax then add r13,rax).
Everything else byte-identical. 20+ source variants did not change the swap.
Second blocker: arg0 drop of relocate helper 1405D1380 is in ltcg_proved_args.json
but not in build/ltcg_dropped_args.json, so submit.py refuses an EQUAL match
until the verifier adds that entry (argument 1) to the reviewed table.
