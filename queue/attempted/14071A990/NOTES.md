
## 2r-pty9 (claude), 2026-12-12 23:55:00

Protobuf-style size: optional field (has bit 0) costs 1 + sub_140A6BCC0(+0x18), plus sub_140A6CFB0(&+8) when the +8 container is non-empty; cached at +0x14. The original keeps the running size in r8 and this in r9 across both calls (volatile registers), so the compiler knew those callees leave them alone (whole-program register knowledge). Not reproducible from a single unit.

## 2r-9zy1 (claude), 2026-12-20 14:01:38

# 0x14071A990

Drafted by tools/pbsize.py (protoc 2.6.1 ByteSize, see the draft in candidate.cpp); the compare: Z:\home\claude\iblis-2r\work\14071A990\candidate.cpp(29): error C2535: 'int Object_14071A6A0::ByteSize(void) const': member function already defined or declared
