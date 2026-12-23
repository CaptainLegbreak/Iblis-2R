1409A02F0 (duplicate group g0800, 641 B; seed 1409A0060): 3 compile attempts, all DIFF. Best diff: Dummy_1409A02F0::InsertGap: ours is 642 bytes, the original is 641. Port: ported seed 1409A0060; 4 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:


Round 9 instr_diff.py first mismatch before source change:
target_instructions=145 candidate_instructions=146
target_bytes=641 candidate_bytes=642 size_diff=1
FIRST_DIFF line=8 target_offset=+0x1a candidate_offset=+0x1a
  target: mov rsi, rdx
  cand:   mov rdi, rdx
  field:  register number rsi -> rdi
  bytes:  target 48 8b f2 / candidate 48 8b fa

Round 9 (instr_diff.py; 5 attempts, one source change each). Best unchanged: 642 vs 641 B (size diff +1 B), first diff +0x1a (register number rsi -> rdi). A1: removed first const qualifier -> first diff +0x0 [reverted]. A2: wrapped first return expression in parentheses -> first diff +0x1a [reverted]. A3: removed second const qualifier -> first diff +0x1a [reverted]. A4: trailing space in first struct (no codegen) -> first diff +0x1a [reverted]. A5: added comment (no codegen) -> first diff +0x1a [reverted].

Round 11 declaration-order squeeze (4 attempts, one change each). Target map (first 12 lines): rdx=pPosition->rsi; r8->rcx; r9=global table pointer; rbx/rsi/rdi saved. Candidate put pPosition in rdi (line 8 rsi vs rdi). No reorder moved first diff (+0x1a, candidate 642 vs 641 B). Attempts: A1: swap nIndex and nOldSize -> DIFF; first +0x1a; size diff 1 [reverted]; A2: order nIndex,pBegin,nOldSize -> DIFF; first +0x1a; size diff 1 [reverted]; A3: split declarations -> DIFF; first +0x1a; size diff 1 [reverted]; A4: move tGap declaration after pBegin/nIndex/nOldSize -> DIFF; first +0x1a; size diff 1 [reverted]. Best: 642 vs 641 B (size diff +1 B), first diff +0x1a (register number rsi -> rdi).
