1410022C0 (duplicate group g1223, 1049 B; seed 141001CE0): 3 compile attempts, all DIFF. Best diff: sub_00000001410022C0: ours is 1050 bytes, the original is 1049. Port: ported seed 141001CE0; 1 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=236 candidate_instructions=236
target_bytes=1049 candidate_bytes=1050 size_diff=1
FIRST_DIFF line=33 target_offset=+0x89 candidate_offset=+0x89
  target: xorps xmm9, xmm9
  cand:   mov eax, dword ptr [r14 + 0x38]
  field:  opcode/mnemonic (xorps -> mov)
  bytes:  target 45 0f 57 c9 / candidate 41 8b 46 38

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 1050 vs 1049 B (size diff +1 B), first diff +0x89 (opcode/mnemonic (xorps -> mov)). A1: removed first const qualifier -> first diff +0x89 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x89 [reverted]. A3: changed first ++i to i++ -> first diff +0x89 [reverted]. A4: removed second const qualifier -> first diff +0x89 [reverted]. A5: trailing space in first struct (no codegen) -> first diff +0x89 [reverted].

Round 11 declaration-order squeeze (4 attempts, one change each). Target map (first 12 lines): r11=rsp; rbx saved [r11+20]; pushes rbp/rsi/rdi/r12/r14; rbp=frame [r11-78]; stack 0x150. Candidate identical here. Step declaration reorders did not move first diff line 33 +0x89 xorps vs mov; candidate 1050 vs 1049 B. Attempts: A1: order vStepY,vStepZ,vStepX,vPoint -> DIFF; first +0x89; size diff 1 [reverted]; A2: swap vStepZ and vStepX -> DIFF; first +0x89; size diff 1 [reverted]; A3: swap aPoints and vPoint -> DIFF; first +0x3; size diff 4 [reverted]; A4: order vStepY,vStepX,vStepZ,vPoint -> DIFF; first +0x89; size diff 1 [reverted]. Best: 1050 vs 1049 B (size diff +1 B), first diff +0x89 (opcode/mnemonic (xorps -> mov)).
