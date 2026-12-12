
## 2r-gg31 (claude), 2026-12-12 23:26:27

# 0x140A30DB0

Posts a 24-byte message to 0x140A60560 at this+0x18: two pointer arguments, then an 8-byte header
(u16 type 0x800A, u8 0x80, s32 -1).

Closest form (candidate.cpp): fill a whole message temporary, copy it to a second message, pass the copy. That gives
the same temporaries, the movups/movsd copy and the frame size. Still different: the original addresses the frame
through rax ("mov rax,rsp", then [rax-0x38] and so on), stores the header type as an immediate, and schedules the
"add rcx" between the two argument stores. Same shape for 140A30D10/D60/DB0/E00 and 140A357C0.

Tried: separate data/header temporaries, constructors taking references or values, aggregate init, array-backed
data, a by-value inline post helper, a signed type field.
