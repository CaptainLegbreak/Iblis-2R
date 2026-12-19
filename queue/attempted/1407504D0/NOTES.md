
## 2r-8hpw (claude), 2026-12-19 22:25:59

# 0x1407504D0: protobuf message size (five optional fields)

Logic is right (two length-prefixed strings at +0x18/+0x20, a 64-bit varint at +0x28 through 0x140A6BCC0, two
32-bit varints at +0x30/+0x34, unknown fields through 0x140A6CFB0, size cached at +0x14).

Blocked on register allocation across middleware: the original keeps `this` (r9), the running size (r8) and the
has-bits (r10) in volatile registers across the calls to 0x140A6BCC0 and 0x140A6CFB0 with no saved registers, which
only whole-program allocation gives. Those callees are middleware, so their bodies can't be brought into the unit.
Same blocker as 0x141196460 and 0x14072D8E0.
