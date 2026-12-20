
## 2r-5d28 (claude), 2026-12-20 00:43:14

# 0x140718670 notes (chat 2r-5d28)

protobuf 2.x message size with its length prefix: has-bits at +0x10 (bit 0 a bool, bit 1 uint32 at +0x18, bits 2
and 3 bools, bit 4 uint32 at +0x20), unknown fields through 0x140A6CFB0, size cached at +0x14, returns
VarintSize32(size) + size. Logic is right in best.cpp (334 B against 308 B).

Same blocker as 0x1407408A0 and 0x1407185E0: the original keeps the running size, the message and the constants
1 and 2 in r8-r11 across the unknown-fields call. best.cpp defines that middleware function and its leaves
`static __declspec(noinline)` (copied from 0x1407408A0's attempt), which gets r8/r9/r11 kept, but our build
still hoists the constants 2 and 3 into rbx/rdi (push/pop) where the original keeps 2 in r9 and writes 3 as a
literal; and the helper's own body is compared and differs by an rsi/rdi swap. Tried: the if/else varint form
(as 0x1407408A0), int vs unsigned totals, return order.
