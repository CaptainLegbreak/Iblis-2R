
## 2r-l3q4 (claude), 2026-12-17 01:04:45

# 0x140F77D40 (lane 3, 2r-l3q4)

Destructor: vtable 17B1B50, frees +0x58 through the free hook (g_DE7278 or 1407E3030), drops the ref on +0x50
(destroy + free on last), base vtable 17560E8, tail-calls 1407ECCF0(this+0x18). The source in
work/140F77D40/candidate.cpp is 2 bytes off: only rbx's home slot differs ([rsp+0x10] in the original vs our
[rsp+8]). An unused second parameter did not move it. Released when the lanes were stopped; worth one more try
as a member dtor or with the base as a real class.
