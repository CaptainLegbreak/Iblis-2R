1408532C0 (duplicate group g0707, 885 B; seed 1408523E0): 3 compile attempts, all DIFF. Best diff: sub_00000001408532C0: ours is 886 bytes, the original is 885. Port: ported seed 1408523E0; 4 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=191 candidate_instructions=190
target_bytes=885 candidate_bytes=886 size_diff=1
FIRST_DIFF line=1 target_offset=+0x0 candidate_offset=+0x0
  target: mov qword ptr [rsp + 8], rcx
  cand:   push r14
  field:  opcode/mnemonic (mov -> push)
  bytes:  target 48 89 4c 24 08 / candidate 41 56

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 886 vs 885 B (size diff +1 B), first diff +0x0 (opcode/mnemonic (mov -> push)). A1: removed first const qualifier -> first diff +0x0 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x0 [reverted]. A3: changed first ++i to i++ -> first diff +0x0 [reverted]. A4: removed second const qualifier -> first diff +0x0 [reverted]. A5: added comment (no codegen) -> first diff +0x0 [reverted].

Round 11 declaration-order squeeze (4 attempts, one change each). Target map (first 12 lines): rcx=pUnused homed at [rsp+8]; rdx=nMinBuckets->r8; then push r14. Candidate starts push r14 and does not home rcx. No reorder moved first diff (offset 0; candidate 886 vs 885 B). Attempts: A1: swap fCount and fMaxLoad -> DIFF; first +0x0; size diff 1 [reverted]; A2: move nBuckets declaration to top -> DIFF; first +0x0; size diff 1 [reverted]; A3: move nBuckets after fMaxLoad -> DIFF; first +0x0; size diff 1 [reverted]; A4: probe use after fCount -> DIFF; first +0x0; size diff 1 [reverted]. Best: 886 vs 885 B (size diff +1 B), first diff +0x0 (opcode/mnemonic (mov -> push)).
