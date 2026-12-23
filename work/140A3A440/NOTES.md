140A3A440 (duplicate group g0835, 576 B; seed 140A3A200): 3 compile attempts, all DIFF. Best diff: Blocks_140A3A440::Upload: ours is 568 bytes, the original is 576. Port: ported seed 140A3A200; 1 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:


Round 9 instr_diff.py first mismatch before source change:
target_instructions=150 candidate_instructions=152
target_bytes=576 candidate_bytes=568 size_diff=-8
FIRST_DIFF line=3 target_offset=+0xa candidate_offset=+0xa
  target: push rbp
  cand:   push rbx
  field:  register number rbp -> rbx
  bytes:  target 55 / candidate 53

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 568 vs 576 B (size diff -8 B), first diff +0xa (register number rbp -> rbx). A1: wrapped first return expression in parentheses -> first diff +0xa [reverted]. A2: changed first int to signed int -> first diff +0xa [reverted]. A3: changed first long long to long -> first diff +0xa [reverted]. A4: trailing space in first struct (no codegen) -> first diff +0xa [reverted]. A5: added comment (no codegen) -> first diff +0x0 [reverted].
