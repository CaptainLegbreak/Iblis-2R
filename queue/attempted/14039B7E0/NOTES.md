
## 2r-cx7a (claude), 2026-12-23 09:42:24Z

1273 of 1324 bytes, frame, registers of all variables and stack slots right. Left: the original keeps the constant 0 in r12d from the first stat lookup after the else branch on (xor r12d,r12d; mov edi,r12d on every zero path, +0x1F2..+0x2F8, and the r12 stores at +0x4E3), ours uses immediates, which also merges the reloads at +0x254/+0x261; the third clamp of the defense at +0x3E0 is test;mov edx,100;cmovs in the original, a branch in ours. Passing the third clamp through MAX(x, 0) brings the zero register back but turns the first two ifs into cmovs. What got here: player branch works on copies (nModRate, nModDefense) passed by address, the outer pair are references to locals (keeps the first two ifs as branches), rate and dexterity in one expression, sub_14006CAE0 version as a small class. walk run from C04: nothing better.

## 2r-l26c (claude), 2026-12-23 14:36:51Z

## 2r-l26c, 2026-12-23
Started from 2r-cx7a's notes. The player branch works on two copies whose addresses it passes, set back at its end; `int&` to the outer rate and defense keeps the
first two clamps as branches; the image's third clamp is a cmovs. Any cmov form for the third makes the first two cmovs too (90 and 210 combinations: locals,
pointers, a struct, an array, D2_MAX in and out). The image's zero in r12d (set again on each path from 0x14039B9D2 on) comes with that cmovs. 1,282 of 1,324 bytes.
