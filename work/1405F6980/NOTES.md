1405F6980 (duplicate group g0408, 423 B; seed 1405AE1E0): 3 compile attempts, all DIFF. Best diff: sub_00000001405F6980: 23 byte(s) differ, first at +0x4: ours 08 57 48 83 ec 60 83 39 / original 10 57 48 83 ec 60 83 39. Port: ported seed 1405AE1E0; 2 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=125 candidate_instructions=125
target_bytes=423 candidate_bytes=423 size_diff=0
FIRST_DIFF line=1 target_offset=+0x0 candidate_offset=+0x0
  target: mov qword ptr [rsp + 0x10], rbx
  cand:   mov qword ptr [rsp + 8], rbx
  field:  displacement value 0x10 -> 0x8
  bytes:  target 48 89 5c 24 10 / candidate 48 89 5c 24 08

Round 9 (instr_diff.py; 5 attempts, one source change each). Best: 423 vs 423 B (size diff +0 B), 125 vs 125 instructions, lines 3+0; first diff +0x6 (immediate 0x60 -> 0x50). A1: removed dummy local struct T/q line in direct branch -> first diff moved +0x4 -> +0x6; size 423 unchanged [kept]. A2: duplicated mode guard inside then branch with early return -> first diff stayed at +0x0 [reverted]. A3: changed nMode == 0 to !nMode -> first diff stayed at +0x0 [reverted]. A4: named lambda temporary tLambda and moved it into call -> first diff stayed at +0x0; size -2 B [reverted]. A5: tested nMode != 0 first and swapped source branch order -> first diff +0x6 but size +7 B (worse) [reverted].
