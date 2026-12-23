1410C03D0 (duplicate group g1268, 426 B; seed 1410C0220): 3 compile attempts, all DIFF. Best diff: sub_00000001410C03D0: ours is 427 bytes, the original is 426. Port: ported seed 1410C0220; 1 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=115 candidate_instructions=116
target_bytes=426 candidate_bytes=427 size_diff=1
FIRST_DIFF line=1 target_offset=+0x0 candidate_offset=+0x0
  target: push rbp
  cand:   push rsi
  field:  register number rbp -> rsi
  bytes:  target 40 55 / candidate 40 56

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 427 vs 426 B (size diff +1 B), first diff +0x0 (register number rbp -> rsi). A1: removed first const qualifier -> first diff +0x0 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x0 [reverted]. A3: removed int from first unsigned int declaration -> first diff +0x0 [reverted]. A4: changed first int to signed int -> first diff +0x0 [reverted]. A5: removed second const qualifier -> first diff +0x0 [reverted].

Round 11 declaration-order squeeze (4 attempts, one change each). Target map (first 12 lines): rcx=tFrom->r14; rdx=pSize->r12; r8=pUnused->r15; rbp=local (candidate put it in rsi). Candidate matched r12/r14/r15 but pushed rsi where target pushes rbp. Kept attempt 3: order nSize,tSource,nUses; first diff moved 0->+0x14 (candidate 425 vs target 426 B). Attempts: A1: order nUses,tSource,nSize -> DIFF; first +0x0; size diff -5 [reverted]; A2: order nUses,nSize,tSource -> DIFF; first +0x0; size diff -6 [reverted]; A3: order nSize,tSource,nUses -> DIFF; first +0xe; size diff -1 [kept]; A4: order nSize,nUses,tSource -> DIFF; first +0x0; size diff -6 [reverted]. Best: 425 vs 426 B (size diff -1 B), first diff +0xe (register number rax -> r13; operand 1 type 3 -> 1).
