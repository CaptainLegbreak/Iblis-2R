140A38210 (duplicate group g0832, 887 B; seed 140A37420): 3 compile attempts, all DIFF. Best diff: CmdListImpl_140A38210::CmdListImpl_140A38210: ours is 885 bytes, the original is 887. Port: ported seed 140A37420; 3 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:


Round 9 instr_diff.py first mismatch before source change:
target_instructions=182 candidate_instructions=183
target_bytes=887 candidate_bytes=885 size_diff=-2
FIRST_DIFF line=7 target_offset=+0x12 candidate_offset=+0x12
  target: mov r8, qword ptr [rdx + 8]
  cand:   mov rbx, rcx
  field:  instruction length 4 -> 3; displacement size 1 -> 0; register number r8 -> rbx; operand 1 type 3 -> 1
  bytes:  target 4c 8b 42 08 / candidate 48 8b d9

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 885 vs 887 B (size diff -2 B), first diff +0x12 (instruction length 4 -> 3; displacement size 1 -> 0; register number r8 -> rbx; operand 1 type 3 -> 1). A1: removed first const qualifier -> first diff +0x12 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x12 [reverted]. A3: changed first int to signed int -> first diff +0x12 [reverted]. A4: removed second const qualifier -> first diff +0x12 [reverted]. A5: trailing space in first struct (no codegen) -> first diff +0x12 [reverted].

Round 11 declaration-order squeeze (4 attempts, one change each). Target first diff line 7 +0x12 (mov r8,[rdx+8] vs mov rbx,rcx). Constructor has only tError local; member-initializer reorder attempts did not move first diff. Candidate 885 vs 887 B. Attempts: A1: swap tSamplers and tViews initializers -> DIFF; first n/a; size diff None [reverted]; A2: move tCompute before tGraphics -> DIFF; first n/a; size diff None [reverted]; A3: split tError declaration/assignment -> DIFF; first n/a; size diff None [reverted]; A4: reorder tError initialization probe -> DIFF; first n/a; size diff None [reverted]. Best: 885 vs 887 B (size diff -2 B), first diff +0x12 (instruction length 4 -> 3; displacement size 1 -> 0; register number r8 -> rbx; operand 1 type 3 -> 1).
