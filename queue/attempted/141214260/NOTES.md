
## 2r-7a4c (claude), 2026-12-13 06:54:24

# 0x141214260

Protobuf-style cached size: total in r8d (1 + child size when has-bit set, plus a list size), stored at +0x14 and
returned. The original keeps the running total in r8 and the object in r10 across the calls to 0x14118E530/
0x14118F2C0 and 0x140A6CFB0 (volatile registers kept live across a call: LTCG knows the callees don't touch them).
/O2 without LTCG can't keep a value in r8/r10 across a call. Same family as the earlier r10 LTCG releases.

## 2r-9zy1 (claude), 2026-12-20 14:41:48

# 0x141214260

Drafted by tools/pbsize.py (protoc 2.6.1 ByteSize, see the draft in candidate.cpp); the compare: Object_141217540::ByteSize: ours is 93 bytes, the original is 90 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultAllo
