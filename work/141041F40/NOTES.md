141041F40 (duplicate group g1254, 369 B; seed 1410409E0): 3 compile attempts, all DIFF. Best diff: sub_0000000141041F40: ours is 370 bytes, the original is 369. Port: ported seed 1410409E0; 3 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=90 candidate_instructions=10
target_bytes=369 candidate_bytes=30 size_diff=-339
FIRST_DIFF line=3 target_offset=+0x6 candidate_offset=+0x6
  target: mov rbx, qword ptr [rip + 0xdcd273]
  cand:   mov rbx, rcx
  field:  instruction length 7 -> 3; displacement size 4 -> 0; operand 1 type 3 -> 1
  bytes:  target 48 8b 1d 73 d2 dc 00 / candidate 48 8b d9

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 370 vs 369 B (size diff +1 B), first diff +0x10 (immediate 0x141042039 -> 0x14104203a). A1: removed first const qualifier -> first diff +0x10 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x10 [reverted]. A3: removed int from first unsigned int declaration -> first diff +0x10 [reverted]. A4: changed first int to signed int -> first diff +0x10 [reverted]. A5: changed first long long to long -> first diff +0x10 [reverted].

Round 11 declaration-order squeeze (4 attempts, one change each). Target map (first 12 lines): rbx=g_E0F1C0 (pObject); rbp=copy of pObject; rsi=int g_D37F38 (TypeId); rdi=qword g_DEA0C0 (Registry). Candidate swapped rsi/rdi (rsi=Registry, rdi=TypeId). No reorder improved; baseline kept (first diff +0x10 byte, candidate 370 vs 369 B). Attempts: A1: swap pObject and pRegistry -> DIFF; first +0x10; size diff 1 [reverted]; A2: move pDead before pObject -> DIFF; first +0x6; size diff -21 [reverted]; A3: remove pDead (probe) -> COMPILE_ERROR; first n/a; size diff None [reverted]; A4: move pShared declaration before sub call -> DIFF; first +0x10; size diff -6 [reverted]. Best: 370 vs 369 B (size diff +1 B), first diff +0x10 (immediate 0x141042039 -> 0x14104203a).
