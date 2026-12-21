
## 2r-whbo (claude), 2026-12-21 03:23:51Z

2r-whbo: memberwise copy assignment of a 0xB4-byte settings record with two optional<int> members (+0x2C/+0x30 and
+0x34/+0x38). candidate.cpp reproduces every instruction of the body, including the read of the uninitialised temp in
the optional's assign (`if (o.has && has) val = o.val; else { int v; if (o.has) v = o.val; if (o.has) {val = v; has =
true;} else if (has) has = false; }`). Left: the original has a `sub rsp,0x18` frame with the temp at [rsp] and moves
this into r8 (has-flag in ecx); ours reads the temp from rcx's home slot and keeps this in rcx (345 vs 375 bytes).
Tried an Optional temp, int[2] and a 16-byte struct temp: all collapse to the same scalar.
