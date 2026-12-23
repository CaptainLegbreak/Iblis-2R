140FE6C60 (duplicate group g1219, 999 B; seed 140FE6460): 3 compile attempts, all DIFF. Best diff: sub_0000000140FE6C60: ours is 1005 bytes, the original is 999. Port: ported seed 140FE6460; 1 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=250 candidate_instructions=252
target_bytes=999 candidate_bytes=1005 size_diff=6
FIRST_DIFF line=3 target_offset=+0x3 candidate_offset=+0x3
  target: push rdi
  cand:   push r13
  field:  instruction length 1 -> 2; register number rdi -> r13
  bytes:  target 57 / candidate 41 55

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 1005 vs 999 B (size diff +6 B), first diff +0x3 (instruction length 1 -> 2; register number rdi -> r13). A1: removed first const qualifier -> first diff +0x3 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x3 [reverted]. A3: changed first i++ to ++i -> first diff +0x3 [reverted]. A4: changed first int to signed int -> first diff +0x3 [reverted]. A5: removed second const qualifier -> first diff +0x0 [reverted].
