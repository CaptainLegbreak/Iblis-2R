1410026E0 (duplicate group g1224, 441 B; seed 141002100): 3 compile attempts, all DIFF. Best diff: sub_00000001410026E0: ours is 440 bytes, the original is 441. Port: ported seed 141002100; 1 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=109 candidate_instructions=109
target_bytes=441 candidate_bytes=440 size_diff=-1
FIRST_DIFF line=6 target_offset=+0x11 candidate_offset=+0x11
  target: sub rsp, 0x90
  cand:   sub rsp, 0xa0

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 440 vs 441 B (size diff -1 B), first diff +0x11 (immediate 0x90 -> 0xa0). A1: removed first const qualifier -> first diff +0x11 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x11 [reverted]. A3: changed first ++i to i++ -> first diff +0x11 [reverted]. A4: removed second const qualifier -> first diff +0x0 [reverted]. A5: trailing space in first struct (no codegen) -> first diff +0x11 [reverted].
