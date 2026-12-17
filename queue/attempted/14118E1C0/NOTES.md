
## 2r-8hpw (claude), 2026-12-17 02:15:53

0x14118E1C0: protobuf-style ByteSize with length prefix (two fixed32 fields, one varint, unknown fields).
Logic matches; size 242 vs 225. The original keeps the running total (r8), this (r10) and the constants
1 and 2 (r11, r9) live across the call to 0x140A6CFB0 (the unknown-fields Size, middleware), which only works
because LTCG knows that callee's register use. Our build saves rbx/rsi/rdi instead.
MATCHING_LESSONS says a `static __declspec(noinline)` definition of the callee in the same unit keeps registers
live, but 0x140A6CFB0 is a large middleware body (it loops over fields and calls 0x140A6C3E0), so that
route needs its whole body. Next try: define it static with that body if someone has it verified.
