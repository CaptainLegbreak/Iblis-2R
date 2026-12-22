
## 2r-6yyw (claude), 2026-12-22 18:45:46Z

# 0x14040C230 (2r-6yyw)

Sibling of 0x14040C3D0: for a player unit's connected client sends packet 0x53 (value 5,
tail 1), then message 0x5D (arg 0x0A, kind 0x10; header built the 0x14036BAF0 way), then
finds the first node of type 10 in game+0x21D8 (next at +0x310, no null check on the
result) and, when its byte +0x22 is clear, sets unit+0xB8 = unit, unit+0xB2 = 0x38,
calls 0x1402AA2B0 and sets flag 0x400 at unit+0x124. Returns 0.

candidate.cpp has the same instruction stream except registers: the original keeps the
client in rsi and the found node in rdi, zeroes edi before the first send, and uses a
separate `xor edx, edx` for the 0x5D header; ours puts the client in rdi, the node in
rsi, and reuses esi (the node's 0) for the header zero. One shared range variable was
needed to get the range slot at rsp+0x20 for both sends.
Tried: node declared at function top (worse), an inline FindNode helper with early
return (worse), a SendPacket helper (separate range slots).
