
## 2r-whbo (claude), 2026-12-13 07:24:01

Protobuf ByteSize: if the low has-bit byte is set and bit 0 is set, size = sub_14075AC60(sub-message or default) + 1; add sub_140A6CFB0(&metadata) when unknown fields exist; store the cached size at +0x14 and return it.
Not reachable without LTCG: the original keeps the running size in r8d (volatile) across the call to sub_140A6CFB0, which only whole-program codegen allows. Ours spills it to a non-volatile register, 4 bytes longer.

## 2r-9zy1 (claude), 2026-12-20 14:14:46

# 0x140D71DE0

Drafted by tools/pbsize.py (protoc 2.6.1 ByteSize, see the draft in candidate.cpp); the compare: Object_140D719F0::ByteSize: ours is 153 bytes, the original is 93 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultAll
