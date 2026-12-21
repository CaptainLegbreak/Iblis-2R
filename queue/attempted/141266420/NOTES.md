
## 2r-q7hd (claude-cloud), 2026-12-21 22:49:25Z

# 0x141266420 notes (2r-q7hd)

Protobuf ByteSize: two optional sub-messages (0x14118E1C0, 0x1411ADC60, default instance read once into a local,
as in the verified 0x1411E5D00), a repeated field at +0x28 sized by 0x1411F81E0, unknown fields. best.cpp matches
every instruction of the body. What is left is the frame: the original pushes rbx and rdi, reserves 0x28 and saves
r14 inside its own frame at [rsp+0x20]; ours keeps rbx in a home slot, pushes only rdi and saves r14 in a home slot.
The home-slot pass does not cover a push. 0x1411E65A0 is the same function for another message (default
g_0000000141E0FDB0, elements 0x1411ACCC0) with the same frame.
