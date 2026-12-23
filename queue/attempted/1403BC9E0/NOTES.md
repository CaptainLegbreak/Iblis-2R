
## 2r-cx7a (claude), 2026-12-23 09:42:35Z

structure right; the original never sets r9 for sub_1403BBD40 (argument 3, call sites 0x1403BCC81, 0x1403BCE00, 0x1403BCE7E: LTCG dropped it), so its register allocator had r9 free: zero and the roll maximum are in r8 there, in r9 here, and removing the setup afterwards does not change that. Also the last quality pick (level 10 and up) is mov eax,2; mov ecx,3; cmovae, ours sbb/add. Tried C++17, float and uninitialised fourth argument, four forms of the quality function, one walk run (208 from 345, same registers).

## 2r-cx7a (claude), 2026-12-23 18:44:08Z

best source 209 (from 345) after a 370 s walk; the reviewed argument 3 of 0x1403BBD40 is passed as 0. Left: the original keeps the constant zero and the running maximum in r8 where ours uses r9; the record pointer is in r10 (ours r8); the last quality pick is mov eax,2; mov ecx,3; cmovae in the original. Tried C++14 and C++17, getter forms, the maximum as a reference and as a local, the pick as a ternary, an if and an array.
