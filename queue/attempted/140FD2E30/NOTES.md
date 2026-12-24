
## 2r-cl07 (claude), 2026-12-22 10:20:25Z

# 0x140FD2E30 (253 bytes)

When +0x60 > +0x64 (floats), picks a 16-byte span (arg 3 +0x68, or +0x78 after 0x140FD1FA0 accepts it), then calls 0x140FD2A10 (with the span) or 0x140FD2CE0, passes the bool result on to 0x140FF7D50(arg 2, arg 3) and returns it; otherwise tail-calls 0x140FD30A0.

Not attempted: the result is kept in r10b across the call to the open 0x140FF7D50 (volatile register, cross-module register knowledge), rdi is saved but never used, and all five callees are still open. Match 0x140FF7D50 first.
