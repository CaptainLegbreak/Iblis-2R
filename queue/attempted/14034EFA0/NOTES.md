
## 2r-l36k (claude), 2026-12-24 07:34:19Z

# 0x14034EFA0 notes (2r-l36k)

Client packet, 24 bytes: frame = game clock slot 0x70; result = 0x1403BD7B0(pGame, pPlayer, 0x1403C3C30(pPlayer, npc
guid +9), +5, +0x16, {+0x11,+0x13}, +0x15, {+0xD,+0xF}, +1, +0x17 & 1, false). On result 4 it queues the request on
the game's list at +0x5808: a 0x40-byte node {next, prev, frame, holder} whose holder boxes (0x30 bytes, align 16,
vtable 0x141732478, same holder pattern as the matched 0x140358C10) a capture {player id or -1, pGame, packet}.

candidate.cpp has the logic (about 73 differing lines, no cookie issue once the packet is read through a byte array).
Left: the original builds the capture at [rsp+0x98], then copies it once more into 16-aligned temporaries
([rsp+0x80], [rsp+0xC0], [rsp+0x70]) before the box is allocated, which looks like a std::function made from a lambda
that captures the packet by value (capture moved into the function object, then into the box). Our frame is 0xB8
against 0x108. Tried: by-value / const& / && capture into Construct, a ConstructNode helper, memcpy, a union packet,
walk.py 300 s (215 -> 195). Next idea: model it as std::function<void()> built from a real lambda type with the
box layout, or a holder template whose constructor takes the callable by value.
