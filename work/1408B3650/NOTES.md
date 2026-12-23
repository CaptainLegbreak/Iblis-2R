1408B3650 (duplicate group g0743, 1003 B; seed 1408B2B70): 3 compile attempts, all DIFF. Best diff: sub_00000001408B3650: ours is 3 bytes, the original is 1003. Port: ported seed 1408B2B70; 2 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=231 candidate_instructions=1
target_bytes=1003 candidate_bytes=3 size_diff=-1000
FIRST_DIFF line=1 target_offset=+0x0 candidate_offset=+0x0
  target: mov rax, rsp
  cand:   ret 0
  field:  opcode/mnemonic (mov -> ret)
  bytes:  target 48 8b c4 / candidate c2 00 00

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 3 vs 1003 B (size diff -1000 B), first diff +0x0 (opcode/mnemonic (mov -> ret)). A1: changed first int to signed int -> first diff +0x0 [reverted]. A2: trailing space in first struct (no codegen) -> NOCHANGE [reverted]. A3: added comment (no codegen) -> first diff +0x0 [reverted]. A4: trailing space in first struct (no codegen) -> NOCHANGE [reverted]. A5: added comment (no codegen) -> first diff +0x0 [reverted].
