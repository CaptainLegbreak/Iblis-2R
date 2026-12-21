
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:25:44Z

# 0x140674240 (lane 2, 2r-s48u, Dec 21)

Control::SetPosition(Point by value): virtual slot 17 (0x88) decides; on a change it stores the point as one
qword, and when the UI's current widget (UI->+0xD0->+0x190) is this one, calls slot 13 (0x68) and restarts the
timer of the widget 0x1401E3850 returns (0x14067A890); then links +0x550's widget back to this (+0x160) and makes
it the UI selection (0x14065D670 on UI owner +0x180, then owner +0x198). Returns the virtual's result.
candidate.cpp is 4 bytes off: the original loads the point's y (home slot [rsp+0x3c]) into ecx, ours into edx.
Reading the UI global into a local before the store fixed the other register difference. Tried comparison operand
orders, operator== / operator!= (by ref and by value), a const& and a packed u64 parameter.
