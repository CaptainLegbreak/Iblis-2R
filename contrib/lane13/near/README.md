# Near misses of lane 13 (2026-12-23)

One file per open function: the closest source lane 13 has. Only sources that are closer than `queue/attempted/<VA>/best.cpp` by a point or more,
plus the ones nobody has released yet. None is submitted and none is claimed. Run `python tools/match.py 0x<VA> --scratch --src contrib/lane13/near/<VA>.cpp`.

Score: the search's cost (0 = bytes equal, about 0.45 a byte in an operand, 1 to 2 a moved or changed instruction). "Best" is the score of the
source in queue/attempted. `noalias` or a barrier in the last column: read the rule in docs/MATCHING_LESSONS.md first; noalias has to be on as few
callees as possible and labelled, a barrier may only stand in a copied-in callee body.

| VA | Bytes | Score | Best | What is left |
|---|---|---|---|---|
| 14002CE20 | 63 | 1.0 | 2.25 |  |
| 14005A5C0 | 235 | 2.7 | 10.9 |  |
| 140064370 | 304 | 4.1 | 18.7 | uses noalias |
| 140067170 | 148 | 2.9 | 4.45 |  |
| 14008B000 | 309 | 3.15 | 4.25 |  |
| 1400C2260 | 300 | 5.0 | 21.25 | uses noalias |
| 1400EC2C0 | 258 | 1.0 | 2.8 |  |
| 1400FD660 | 301 | 3.0 | 5.3 |  |
| 14018A740 | 322 | 5.0 | 14.9 |  |
| 1401AFB80 | 390 | 0.0 | 5.7 | bytes equal here, names not settled (0x140097000) |
| 1401C3590 | 590 | 3.65 | 28.15 | uses noalias |
| 1401C3BA0 | 673 | 4.4 | 40.1 | uses noalias |
| 1401CBD10 | 285 | 5.3 | 7.3 |  |
| 1401CBE30 | 198 | 0.0 | 2.0 | score 0, but match.py gives no verdict: look first |
| 1401D0580 | 873 | 2.0 | 35.3 | uses noalias |
| 1401F9580 | 695 | 3.6 | 26.7 | uses noalias |
| 1401FABC0 | 313 | 2.0 | 3.0 |  |
| 1401FC750 | 592 | 1.4 | 82.85 | uses noalias |
| 14023C720 | 299 | 0.0 | 18.45 | equal with `noalias` on two callees, names not settled; noalias has to be labelled and minimal; uses noalias |
| 14026DFA0 | 148 | 5.6 | 6.95 |  |
| 140273F30 | 134 | 4.0 | 10.3 |  |
| 1402919F0 | 272 | 0.9 | 3.9 |  |
| 1402D5190 | 210 | 5.0 | 7.0 |  |
| 1402FB610 | 252 | 2.0 | 3.6 |  |
| 14030D810 | 385 | 3.4 | 14.25 | uses noalias |
| 14031E6F0 | 138 | 1.9 | 5.6 |  |
| 1403533F0 | 360 | 3.6 | 14.45 |  |
| 1403AD930 | 267 | 22.25 | - |  |
| 1403AE1C0 | 180 | 12.7 | - |  |
| 1403AE2C0 | 256 | 12.25 | - |  |
| 1403BC910 | 202 | 1.7 | 3.4 |  |
| 1403E3A40 | 471 | 2.0 | 32.0 | uses noalias |
| 1403F24F0 | 661 | 2.7 | 18.55 |  |
| 1403FC120 | 1030 | 12.45 | - |  |
| 140402A40 | 543 | 22.8 | - | three registers traded: pCoord/result want rbx, target rsi, list data rdi; everything else is right. The search version (13.4) had the registers right but took X from the register and Y from memory |
| 14040F660 | 265 | 2.7 | 22.05 |  |
| 1404111C0 | 543 | 2.0 | 17.1 |  |
| 140421980 | 305 | 2.3 | 15.7 |  |
| 140423080 | 709 | 4.8 | 21.85 |  |
| 140435C50 | 309 | 0.0 | 20.1 | only the order of the error blocks at the end |
| 14043C980 | 1160 | 0.0 | 16.15 | only the order of the three error blocks at the end |
| 14043DDD0 | 335 | 1.35 | 5.35 |  |
| 140440B20 | 221 | 2.0 | 4.0 |  |
| 140440E00 | 584 | 8.3 | - | order of `mov eax,[rsi]` and `mov al,1` |
| 140443B00 | 646 | 43.4 | - |  |
| 14044F2A0 | 1213 | 5.25 | 19.55 | uses noalias |
| 140453320 | 647 | 4.6 | - | two `cmp dword [rbx],1` where the image has `mov eax,[rbx]; cmp eax,1` (both in the inlined owner setter) |
| 140455850 | 806 | 3.0 | 15.15 |  |
| 140459340 | 444 | 3.35 | - |  |
| 140466400 | 423 | 20.45 | - | the image keeps zero in r13 and stores the scratch block field by field |
| 14046B580 | 635 | 2.0 | - | the zero of an unused argument (`xor r8d`) lets `mov [rsp+20],esi` move above `mov rdx,rbx` |
| 14046BE30 | 532 | 23.85 | - |  |
| 14046EFE0 | 495 | 17.0 | - | seed roll: `mov r14d,r8d; mul r8d; mov [28],r8d`, seen in no solved function; has a labelled barrier in a copied-in callee; uses _ReadWriteBarrier |
| 14046F4F0 | 518 | 1.85 | - | `movsx ecx; mov [rax+20],ecx; mov rcx,rax`, ours in eax and rdi |
| 1404739D0 | 588 | 5.9 | - | only the spill of the unused first argument to its home slot, where a local lives later (same in 14036AF70) |
| 140474290 | 478 | 10.0 | - |  |
| 14047A460 | 405 | 5.0 | 17.5 |  |
| 1404A2E60 | 610 | 4.6 | 5.6 |  |
| 1404AC4B0 | 465 | 1.35 | 5.35 |  |
| 14051C780 | 512 | 1.8 | 5.4 |  |
| 14051EE80 | 27 | 2.0 | 4.0 |  |
| 140528750 | 17 | 4.0 | 6.3 |  |
| 140528770 | 17 | 3.6 | 6.3 |  |
| 140682400 | 269 | 2.8 | 3.8 |  |
| 1406ABFE0 | 205 | 5.0 | 7.0 |  |
| 1406C5C30 | 714 | 2.45 | 31.35 | uses noalias |
| 1406CC010 | 232 | 2.45 | 4.0 |  |
| 1406CF8F0 | 227 | 5.0 | 10.6 | uses noalias |
| 14070FEE0 | 408 | 0.0 | 3.0 | bytes equal here, names not settled (0x140710B40) |
| 1407E2D60 | 152 | 6.0 | 9.7 |  |
| 1407E85B0 | 104 | 2.0 | 4.0 |  |
| 1408B6140 | 437 | 3.4 | 27.3 | uses noalias |
| 1408F7D10 | 120 | 3.15 | 6.7 |  |
| 140912E60 | 392 | 3.0 | 6.0 |  |
| 140936AA0 | 52 | 1.0 | 2.8 |  |
| 1409483E0 | 529 | 0.0 | 14.9 | bytes equal here, names not settled (Vector_1409C78C0::Resize) |
| 1409695C0 | 210 | 1.4 | 4.0 |  |
| 14097D8E0 | 348 | 3.0 | 5.4 |  |
| 140B38100 | 353 | 3.9 | 6.8 | uses noalias |
| 140BB57A0 | 240 | 3.0 | 4.0 |  |
| 140C1E0A0 | 226 | 4.5 | 8.4 | uses noalias |
| 140CBA590 | 265 | 4.5 | 6.75 |  |
| 140CBE290 | 180 | 3.6 | 23.9 | uses noalias |
| 140D06830 | 192 | 6.0 | 15.65 |  |
| 140D088D0 | 118 | 6.0 | 22.6 | uses noalias |
| 140E07670 | 189 | 2.0 | 5.3 |  |
| 140FCAC00 | 185 | 2.7 | 6.0 |  |
| 140FCAD50 | 185 | 2.7 | 6.0 |  |
| 14103FF20 | 272 | 3.3 | 7.0 |  |
| 141087060 | 141 | 31.3 | - |  |
| 1410870F0 | 151 | 11.9 | - |  |
| 1410873C0 | 162 | 8.7 | - |  |
| 14117BC20 | 344 | 2.0 | 8.65 |  |
| 14126F7D0 | 2112 | 0.9 | - |  |
| 1412931B0 | 303 | 2.35 | 3.35 |  |
| 141294F00 | 561 | 1.9 | 4.15 |  |
| 1413879A0 | 268 | 0.9 | 6.5 |  |
| 141387AB0 | 268 | 0.9 | 6.5 |  |
| 1413CD0A0 | 1708 | 0.45 | - |  |
| 1413D4960 | 1074 | 0.0 | - | EQUAL with `python tools/match.py`, written by pblbs.py; not on the queue, check whether it is library code first |
| 1414354B0 | 22 | 1.9 | 6.9 |  |
| 14143BD60 | 161 | 1.7 | 2.7 |  |
| 1414D0A30 | 306 | 3.1 | 5.0 |  |
| 1414E3200 | 328 | 5.0 | - |  |
| 1414EC7C0 | 182 | 3.0 | 4.0 |  |
