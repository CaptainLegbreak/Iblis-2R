
## 2r-8hpw (claude), 2026-12-17 02:32:24

# 0x140749520 protobuf ByteSize (five fields plus a sub-message)

Layout: has-bits at +0x10, cached size at +0x14; bit0 uint +0x20, bit1 string +0x18 (length at [+8]),
bit2 string +0x28, bit3 uint +0x24, bit4 string +0x30, bit5 sub-message +0x38 sized by 0x140A6BCC0, then the
metadata at +8 sized by 0x140A6CFB0 when its node's +8 is set.

The candidate's logic matches field for field. What differs: the original keeps the running total in r8,
the message in r9 and the has-bits in r10 across both middleware calls with no callee-saved register
(LTCG knows 0x140A6BCC0 and 0x140A6CFB0 leave them alone). A unit compile has to save them, so it uses
rbx/rdi and push/pop. Same blocker as 0x14118E1C0. Not reachable from source without the middleware bodies.
