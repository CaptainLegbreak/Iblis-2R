# Near misses of lane 13 (2026-12-23)

One file per open function: the closest source lane 13 has. Only sources that are closer than `queue/attempted/<VA>/best.cpp` by a point or more,
plus the ones nobody has released yet. None is submitted and none is claimed. Run `python tools/match.py 0x<VA> --scratch --src contrib/lane13/near/<VA>.cpp`.

Score: the search's cost (0 = bytes equal, about 0.45 a byte in an operand, 1 to 2 a moved or changed instruction). "Best" is the score of the
source in queue/attempted. `noalias` or a barrier in the last column: read the rule in docs/MATCHING_LESSONS.md first; noalias has to be on as few
callees as possible and labelled, a barrier may only stand in a copied-in callee body.

| VA | Bytes | Score | Best | What is left |
|---|---|---|---|---|
| 14002CE20 | 63 | 1.0 | 2.25 |  |
| 14005A4C0 | 235 | 2.7 | 10.9 |  |
| 14005F610 | 304 | 4.1 | 18.7 | uses noalias |
| 140061F80 | 148 | 2.9 | 4.45 |  |
| 14007BF60 | 309 | 3.15 | 4.25 |  |
| 1400C2260 | 300 | 5.0 | 21.25 | uses noalias |
| 1400D4B00 | 258 | 1.0 | 2.8 |  |
| 1400E1420 | 301 | 3.0 | 5.3 |  |
| 140155FE0 | 322 | 5.0 | 14.9 |  |
| 140172230 | 390 | 0.0 | 5.7 | bytes equal here, names not settled (0x1400869B0) |
| 14017D630 | 590 | 3.65 | 28.15 | uses noalias |
| 14017DC40 | 673 | 4.4 | 40.1 | uses noalias |
| 1401897B0 | 285 | 5.3 | 7.3 |  |
| 1401898D0 | 198 | 0.0 | 2.0 | score 0, but match.py gives no verdict: look first |
| 14018E130 | 873 | 2.0 | 35.3 | uses noalias |
| 1401B8B80 | 695 | 3.6 | 26.7 | uses noalias |
| 1401BA190 | 313 | 2.0 | 3.0 |  |
| 1401BBD20 | 592 | 1.4 | 82.85 | uses noalias |
| 1401F75B0 | 299 | 0.0 | 18.45 | equal with `noalias` on two callees, names not settled; noalias has to be labelled and minimal; uses noalias |
| 140227060 | 148 | 5.6 | 6.95 |  |
| 14022D320 | 134 | 4.0 | 10.3 |  |
| 14024A9A0 | 272 | 0.9 | 3.9 |  |
| 14028B950 | 210 | 5.0 | 7.0 |  |
| 1402B37E0 | 252 | 2.0 | 3.6 |  |
| 1402C4900 | 385 | 3.4 | 14.25 | uses noalias |
| 1402D4C00 | 138 | 1.9 | 5.6 |  |
| 1403081C0 | 360 | 3.6 | 14.45 |  |
| 140361C20 | 267 | 22.25 | - |  |
| 1403624B0 | 180 | 12.7 | - |  |
| 1403625B0 | 256 | 12.25 | - |  |
| 140370C00 | 202 | 1.7 | 3.4 |  |
| 14038B5E0 | 471 | 2.0 | 32.0 | uses noalias |
| 140399F20 | 661 | 2.7 | 18.55 |  |
| 1403A3B70 | 1030 | 12.45 | - |  |
| 1403AA3B0 | 543 | 22.8 | - | three registers traded: pCoord/result want rbx, target rsi, list data rdi; everything else is right. The search version (13.4) had the registers right but took X from the register and Y from memory |
| 1403B7060 | 265 | 2.7 | 22.05 |  |
| 1403B8CD0 | 543 | 2.0 | 17.1 |  |
| 1403C9510 | 305 | 2.3 | 15.7 |  |
| 1403CADF0 | 709 | 4.8 | 21.85 |  |
| 1403E9FC0 | 309 | 0.0 | 20.1 | only the order of the error blocks at the end |
| 1403F0F80 | 1160 | 0.0 | 16.15 | only the order of the three error blocks at the end |
| 1403F24E0 | 335 | 1.35 | 5.35 |  |
| 1403F54A0 | 221 | 2.0 | 4.0 |  |
| 1403F5780 | 584 | 8.3 | - | order of `mov eax,[rsi]` and `mov al,1` |
| 1403F84B0 | 646 | 43.4 | - |  |
| 140403C80 | 1213 | 5.25 | 19.55 | uses noalias |
| 140407BC0 | 647 | 4.6 | - | two `cmp dword [rbx],1` where the image has `mov eax,[rbx]; cmp eax,1` (both in the inlined owner setter) |
| 14040A050 | 806 | 3.0 | 15.15 |  |
| 14040DB30 | 444 | 3.35 | - |  |
| 14041ACA0 | 423 | 20.45 | - | the image keeps zero in r13 and stores the scratch block field by field |
| 14041FE20 | 635 | 2.0 | - | the zero of an unused argument (`xor r8d`) lets `mov [rsp+20],esi` move above `mov rdx,rbx` |
| 1404206D0 | 532 | 23.85 | - |  |
| 140423860 | 495 | 17.0 | - | seed roll: `mov r14d,r8d; mul r8d; mov [28],r8d`, seen in no solved function; has a labelled barrier in a copied-in callee; uses _ReadWriteBarrier |
| 140423D60 | 518 | 1.85 | - | `movsx ecx; mov [rax+20],ecx; mov rcx,rax`, ours in eax and rdi |
| 140428300 | 588 | 5.9 | - | only the spill of the unused first argument to its home slot, where a local lives later (same in 14031FB80) |
| 140428BC0 | 478 | 10.0 | - |  |
| 14042EDC0 | 405 | 5.0 | 17.5 |  |
| 140457560 | 610 | 4.6 | 5.6 |  |
| 1404AC4B0 | 465 | 1.35 | 5.35 |  |
| 1404AE400 | 512 | 1.8 | 5.4 |  |
| 1404B0B50 | 27 | 2.0 | 4.0 |  |
| 1404B9E70 | 17 | 4.0 | 6.3 |  |
| 1404B9E90 | 17 | 3.6 | 6.3 |  |
| 140612A50 | 269 | 2.8 | 3.8 |  |
| 14063C820 | 205 | 5.0 | 7.0 |  |
| 140656350 | 714 | 2.45 | 31.35 | uses noalias |
| 14065C5F0 | 232 | 2.45 | 4.0 |  |
| 14065FD50 | 227 | 5.0 | 10.6 | uses noalias |
| 1406A01E0 | 408 | 0.0 | 3.0 | bytes equal here, names not settled (0x1406A0E40) |
| 140771C40 | 152 | 6.0 | 9.7 |  |
| 140777490 | 104 | 2.0 | 4.0 |  |
| 140844CC0 | 437 | 3.4 | 27.3 | uses noalias |
| 140886920 | 120 | 3.15 | 6.7 |  |
| 1408A1840 | 392 | 3.0 | 6.0 |  |
| 1408C5230 | 52 | 1.0 | 2.8 |  |
| 1408D6AB0 | 529 | 0.0 | 14.9 | bytes equal here, names not settled (Vector_140954CB0::Resize) |
| 1408F68F0 | 210 | 1.4 | 4.0 |  |
| 14090AEB0 | 348 | 3.0 | 5.4 |  |
| 140ABE140 | 353 | 3.9 | 6.8 | uses noalias |
| 140B3B830 | 240 | 3.0 | 4.0 |  |
| 140BA33D0 | 226 | 4.5 | 8.4 | uses noalias |
| 140C3F350 | 265 | 4.5 | 6.75 |  |
| 140C430B0 | 180 | 3.6 | 23.9 | uses noalias |
| 140C843B0 | 192 | 6.0 | 15.65 |  |
| 140C86440 | 118 | 6.0 | 22.6 | uses noalias |
| 140D833A0 | 189 | 2.0 | 5.3 |  |
| 140F46930 | 185 | 2.7 | 6.0 |  |
| 140F46A80 | 185 | 2.7 | 6.0 |  |
| 140FBBC50 | 272 | 3.3 | 7.0 |  |
| 141002D90 | 141 | 31.3 | - |  |
| 141002E20 | 151 | 11.9 | - |  |
| 1410030F0 | 162 | 8.7 | - |  |
| 1410F7700 | 344 | 2.0 | 8.65 |  |
| 1411EAE30 | 2112 | 0.9 | - |  |
| 14120E660 | 303 | 2.35 | 3.35 |  |
| 1412103B0 | 561 | 1.9 | 4.15 |  |
| 1412F8D30 | 268 | 0.9 | 6.5 |  |
| 1412F8E40 | 268 | 0.9 | 6.5 |  |
| 14133E990 | 1708 | 0.45 | - |  |
| 141346190 | 1074 | 0.0 | - | EQUAL with `python tools/match.py`, written by pblbs.py; not on the queue, check whether it is library code first |
| 1413A6680 | 22 | 1.9 | 6.9 |  |
| 1413ACED0 | 161 | 1.7 | 2.7 |  |
| 141442400 | 306 | 3.1 | 5.0 |  |
| 141454BD0 | 328 | 5.0 | - |  |
| 14145E190 | 182 | 3.0 | 4.0 |  |
