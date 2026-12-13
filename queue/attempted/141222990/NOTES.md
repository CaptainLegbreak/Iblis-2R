
## 2r-7a4c (claude), 2026-12-13 23:55:21

# 0x141222990 (lite protobuf IsInitialized: one sub-message, one repeated message field)

Body is byte-identical (candidate.cpp, written like matched 0x141177CA0); only rbx's save slot differs: the
original saves it in rdx's home slot ([rsp+0x10] at entry), ours in rcx's ([rsp+0x08]). Same open home-slot-order
family as the 0x1411C4020 ByteSize group (every save one slot higher in the original). Tried: a lambda capturing
the message by reference, a const& alias of the parameter, an extra unused parameter, and a virtual member with a
protobuf-style AllAreInitialized template (that one grows to 116 bytes).
