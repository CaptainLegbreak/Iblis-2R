140A39CA0 (duplicate group g0834, 682 B; seed 140A399F0): 3 compile attempts, all DIFF. Best diff: Binder_140A39CA0::sub_0000000140A39CA0: ours is 683 bytes, the original is 682. Port: ported seed 140A399F0; 2 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=191 candidate_instructions=191
target_bytes=682 candidate_bytes=683 size_diff=1
FIRST_DIFF line=18 target_offset=+0x31 candidate_offset=+0x31
  target: jne 0x140a39cd9
  cand:   jb 0x140a39cd9
  field:  opcode/mnemonic (jne -> jb)
  bytes:  target 75 06 / candidate 72 06

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 683 vs 682 B (size diff +1 B), first diff +0x31 (opcode/mnemonic (jne -> jb)). A1: removed first const qualifier -> first diff +0x0 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x31 [reverted]. A3: changed first int to signed int -> first diff +0x31 [reverted]. A4: removed second const qualifier -> first diff +0x0 [reverted]. A5: added comment (no codegen) -> first diff +0x31 [reverted].
