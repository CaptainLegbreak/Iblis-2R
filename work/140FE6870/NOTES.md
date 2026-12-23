140FE6870 (duplicate group g1218, 980 B; seed 140FE6070): 3 compile attempts, all DIFF. Best diff: sub_0000000140FE6870: ours is 978 bytes, the original is 980. Port: ported seed 140FE6070; 1 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=246 candidate_instructions=249
target_bytes=980 candidate_bytes=978 size_diff=-2
FIRST_DIFF line=2 target_offset=+0x2 candidate_offset=+0x2
  target: push rbx
  cand:   push r14
  field:  instruction length 1 -> 2; register number rbx -> r14
  bytes:  target 53 / candidate 41 56

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 978 vs 980 B (size diff -2 B), first diff +0x2 (instruction length 1 -> 2; register number rbx -> r14). A1: removed first const qualifier -> first diff +0x2 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x2 [reverted]. A3: changed first i++ to ++i -> first diff +0x2 [reverted]. A4: changed first int to signed int -> first diff +0x2 [reverted]. A5: removed second const qualifier -> first diff +0x0 [reverted].
