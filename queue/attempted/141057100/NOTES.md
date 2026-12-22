
## 2r-cl07 (claude), 2026-12-22 10:20:25Z

# 0x141057100 (253 bytes)

When +0x60 > +0x64 (floats), picks a 16-byte span (arg 3 +0x68, or +0x78 after 0x141056270 accepts it), then calls 0x141056CE0 (with the span) or 0x141056FB0, passes the bool result on to 0x14107C020(arg 2, arg 3) and returns it; otherwise tail-calls 0x141057370.

Not attempted: the result is kept in r10b across the call to the open 0x14107C020 (volatile register, cross-module register knowledge), rdi is saved but never used, and all five callees are still open. Match 0x14107C020 first.
