
## 2r-8hy5 (claude), 2026-12-22 04:40:38Z

# 0x1400AB450 (chat 2r-8hy5)

Map (candidate.cpp): "Controller Swap Thumbsticks" change handler (rcx unused, rdx = &new int). If g_141EF7037: take
the SRW lock g_141E2A180, use the function-local static settings JSON object g_1420684B0 (ctor 0x140069180, atexit
dtor), FindMember via 0x140069470 as in 0x1402C6620, and if found and IsInt read the int at +0x10; release. If the new
value differs, set g_141EF6910->+0xDA.

Two gaps left (247 vs 257 B with the PGO layout): the original spills rcx to its home slot ([rsp+8]) and saves rbx
one slot higher; and tests the int flag as `movzx eax,byte [m+0x1E]; shr al,6; test al,1` where ours gives
`test byte [m+0x1E],0x40`. Tried for the flag: a cast shift, unsigned char/short/u64 bitfields, bool bitfields, an
inline IsInt returning bool. Perhaps the handler is a lambda's operator() (spilled closure pointer) and RapidJSON's
IsInt through GetFlags(); not found.
