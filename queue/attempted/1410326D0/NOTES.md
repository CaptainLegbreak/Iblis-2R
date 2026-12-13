
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:35:34

# 0x1410326D0 (lane 3, chat 2r-djd1)

Scaled point: if fScale (+0x14) == 0, clears tScaled (+0xC) and tPosition (+4); otherwise tScaled =
(int)(position * (1/scale)) per axis.

Best: 100 vs 108 (candidate.cpp). Every instruction matches in order (Point with a ctor gives the double dead temp store
and `mov eax, edx` in the zero path; the int->float Vector temp gives the load order). The only difference: the original
keeps the temp Point in its own 0x18 frame ([rsp]); ours uses the home slot ([rsp+8]) and has no sub/add rsp. Tried:
plain struct return, named locals, explicit copy ctor/assign (81). Possibly the real function has more parameters
(home slots taken) or a bigger local.
