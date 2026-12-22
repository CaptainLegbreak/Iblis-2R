
## 2r-7a4c (claude), 2026-12-22 18:39:59Z

# 0x1401AAB80 notes

Client effect: takes the unit's X/Y (static path +0x10/+0x14 for types 2/4/5, else dynamic path words +2/+6, 0 when
no path), takes the next cast id from g_141E11688->+0x68 (wraps 0x7FFFFFFE -> 1, -1 with no global), fires missiles
0x75 and 0x221 through 0x140132740 with (skill 0, level 1, cast id, 0, 0), then plays sound 0x99A on the unit
(0x14010F530).

best.cpp differs only in 7 bytes: cl keeps the global pointer in rdx, the original in rax (and the counter in
edx/ecx instead of ecx/eax). Tried: signed/unsigned counter, helper with/without parameter, if/else and ?: forms,
inline in the body, member type unsigned, coordinate order, declaration order. Callee 0x14010F530 is still open.
