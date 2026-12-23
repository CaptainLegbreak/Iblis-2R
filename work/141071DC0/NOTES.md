141071DC0 (duplicate group g1260, 217 B; reopened; seed attempted 141057370): 6 attempts, all DIFF. Best is attempt 1: 217 B, 61 instructions vs target 217 B, 60 instructions (size diff 0 B); still DIFF at +0x9d because the extra branch path shifts the call target and the instruction stream differs. Attempts: 1) made bool local b, copied to local bResult before the last call and returned it inside the if -> 217 B, 61 ins, DIFF (+0x9d marker mismatch); 2) nested if producing a fresh bResult -> 216 B, DIFF; 3) computed initial bool from pObject->nKind != 0 comparison -> 220 B, DIFF; 4) wrapped handler result in inline Keep(bool) helper -> 216 B, DIFF; 5) wrapped last call in inline CallWithBool(const bool&) helper -> 216 B, DIFF; 6) attempt 1 plus inline Keep(bool) helper -> 217 B, 61 ins, same +0x9d mismatch. Attempt 1 reached 217 B first, but it was still DIFF and the near-miss rule requires 6 failed attempts before release; none produced the target r10b/r10d bool path. Released.

Round 9 instr_diff.py first mismatch before source change:
target_instructions=60 candidate_instructions=61
target_bytes=217 candidate_bytes=217 size_diff=0
FIRST_DIFF line=36 target_offset=+0x86 candidate_offset=+0x86
  target: mov r10b, 1
  cand:   je 0x141071e82
  field:  opcode/mnemonic (mov -> je)
  bytes:  target 41 b2 01 / candidate 74 3a

Round 9 (instr_diff.py; 5 attempts, one source change each). Best: 218 vs 217 B (size diff +1 B), 61 vs 60 instructions, lines 19+0; first diff +0x46 (immediate 0x141071e84 -> 0x141071e85). A1: removed bResult temporary and used one return b after listener call -> first diff moved +0x86 -> +0x46; size 217 -> 216 B (-1 B); 61 -> 60 ins [kept]. A2: used function-scope bResult initialized true -> first diff stayed at +0x46; size 216 B [reverted]. A3: moved bool b declaration to function top -> size 228 B (+11 B); first diff +0xf [reverted]. A4: changed bool b to unsigned char and returned b != 0 -> first diff stayed at +0x46; size 216 B [reverted]. A5: initialized b=false and set true in !nKind branch -> first diff stayed at +0x46; size 218 B (+1 B) [reverted].

Round 9 record correction: best source restored to attempt 1 (216 vs 217 B, size diff -1 B; 60 vs 60 instructions; first diff line 19 offset +0x46, immediate 0x141071e84 -> 0x141071e83; 61-ins source was reverted).

Round 11 declaration-order squeeze (4 attempts, one change each). Target map (first 12 lines): rbx=pObject (r8); rbp=pListener (rdx); rsi=pContext (rcx); bool result target in r10b, candidate in dil; first diff line 19 +0x46 branch target. Initializing bool from !nKind, nKind==0, pObject, or tRange did not remove the line-36 mov; best stays 216 vs 217 B. Attempts: A1: b from !pObject->nKind -> DIFF; first +0x46; size diff 3 [reverted]; A2: b from nKind == 0 -> DIFF; first +0x46; size diff 3 [reverted]; A3: b from pObject argument -> DIFF; first +0x46; size diff -1 [reverted]; A4: b from tRange memory -> DIFF; first +0x46; size diff 3 [reverted]. Best: 216 vs 217 B (size diff -1 B), first diff +0x46 (immediate 0x141071e84 -> 0x141071e83).
