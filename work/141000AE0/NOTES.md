141000AE0 (duplicate group g1222, 480 B; seed 141000900): 3 compile attempts, all DIFF. Best diff: data __xmm@00000000414cb021423f697941fb53f8: 12 byte(s) differ, first at +0x0: ours f8 53 fb 41 79 69 3f 42 / original 00 00 00 00 00 00 00 00. Port: ported seed 141000900; 1 refs mapped. Attempts 2 and 3 retried the same ported source with no source change.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=114 candidate_instructions=114
target_bytes=480 candidate_bytes=480 size_diff=0
FIRST_DIFF line=35 target_offset=+0x82 candidate_offset=+0x82
  target: movups xmm0, xmmword ptr [rsi]
  cand:   movups xmm2, xmmword ptr [rsi]
  field:  register number xmm0 -> xmm2
  bytes:  target 0f 10 06 / candidate 0f 10 16

Round 9 (instr_diff.py; 5 attempts, one source change each). Best: 480 vs 480 B (size diff +0 B), 112 vs 114 instructions, lines 37+0; first diff +0x88 (instruction length 3 -> 5; displacement size 0 -> 1; operand 0 type 1 -> 3). A1: reordered aPoints assignments to 0,1,2,3 -> first diff stayed at +0x82 (line 35) [reverted]. A2: reordered assignments 1,3,2,0 -> first diff stayed at +0x82; 115 ins [reverted]. A3: built aPoints[0] directly from _mm_loadu_ps and derived others from it -> first diff moved +0x82 -> +0x88 (+6 bytes); lines 35-36 matched [kept]. A4: added p0 alias after aPoints[0] -> first diff stayed at +0x88 [reverted]. A5: reordered derived assignments to 1,3,2 after direct aPoints[0] -> first diff stayed at +0x88 [reverted].
