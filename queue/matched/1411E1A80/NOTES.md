# 0x1411E1A80 notes (2r-q7hd)

Protobuf ByteSize: two optional sub-messages (0x141109CA0, 0x1411295A0, default instance read once into a local,
as in the verified 0x1411614C0), a repeated field at +0x28 sized by 0x1411739A0, unknown fields. best.cpp matches
every instruction of the body. What is left is the frame: the original pushes rbx and rdi, reserves 0x28 and saves
r14 inside its own frame at [rsp+0x20]; ours keeps rbx in a home slot, pushes only rdi and saves r14 in a home slot.
The home-slot pass does not cover a push. 0x141161D60 is the same function for another message (default
g_0000000141D20AF0, elements 0x141128600) with the same frame.
