
## 2r-6yyw (claude), 2026-12-22 09:50:48Z

# 0x140C05930 (copy-assign of the optional-member record built by 0x140C05880)

Everything but the two small optional assignments (u64 at 0x60/0x68, int at 0x198/0x19C) matches in candidate.cpp:
text via 0x140069E00, name via 0x140C05A70 (placement-new of its returned value into the member, C++17 elision),
the 0x120-byte value by copy-and-swap (copy ctor 0x1406AE850 into a temporary, swap 0x140C04E40, dtor 0x14008B440).

The original's small optional assigns keep a temporary T in a stack slot ([rsp+0x20], read uninitialised when
the source is empty) and re-test the source flag after the merge; the frame is 0x20 larger and rsi is saved but
unused. Our compiler folds that temporary away every time. Tried: direct assign, copy-and-swap with an inline
Swap, copy then move-assign with an STL-like union {dummy; T}. All give 270 bytes vs 314.
