
## 2r-l6q7 (claude), 2026-12-16 10:09:09

Elapsed milliseconds since a performance-counter start time (same clock as the verified 0x140692660),
written to a protobuf-style submessage: 0x140C84210()+0x270 -> 0x140069A60 -> 0x1407133C0 (mutable submessage),
has-bits |= 2, field +0x20.

Everything matches except one register choice: after the second div the original moves the part into rcx
and builds whole*1e9 in rax, then subtracts the start from rcx (one extra mov, 151 vs 148 bytes). Ours builds
whole*1e9 in r9. Tried: the verified 0x140692660 expression, part+whole order, signed forms, an inline clock
helper, a time-point struct. None moved it.
