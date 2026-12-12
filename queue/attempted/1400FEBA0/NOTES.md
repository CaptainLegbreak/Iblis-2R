
## 2r-gg31 (claude), 2026-12-12 22:44:22

Looks up an object from an 8-byte handle (arg1 = bits 24..63, arg2 = byte at bits 8..15) and tail-calls 0x1400BE470 on it.
The original copies the handle with movsd into a stack local and reloads it as an integer. candidate.cpp (a struct of
two floats copied to a local, bits read through an unsigned long long reinterpret) gives every instruction, but the
local lands in rcx's home slot ([rsp+0x30], frame 0x28) where the original keeps it in its own frame ([rsp+0x20], frame 0x38).
Tried: bitfield struct (register copy, 48 bytes), unions with float/double/u64 (48), by-value inline helper,
a wrapper struct or 2-element array around the local, four unused parameters, align(16) (register copy again).
