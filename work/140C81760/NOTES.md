140C81760 (duplicate group g0988, 555 B; seed 140C6A5F0): 3 compile attempts, all DIFF. Best diff: Tree_140C81760::GetInsertPos: ours is 554 bytes, the original is 555. Port: ported seed 140C6A5F0; 4 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:


Round 9 instr_diff.py first mismatch before source change:
target_instructions=152 candidate_instructions=154
target_bytes=555 candidate_bytes=554 size_diff=-1
FIRST_DIFF line=1 target_offset=+0x0 candidate_offset=+0x0
  target: sub rsp, 0x28
  cand:   sub rsp, 0x38

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 554 vs 555 B (size diff -1 B), first diff +0x0 (immediate 0x28 -> 0x38). A1: removed first const qualifier -> first diff +0x0 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x0 [reverted]. A3: removed int from first unsigned int declaration -> first diff +0x0 [reverted]. A4: removed second const qualifier -> first diff +0x0 [reverted]. A5: trailing space in first struct (no codegen) -> first diff +0x0 [reverted].
