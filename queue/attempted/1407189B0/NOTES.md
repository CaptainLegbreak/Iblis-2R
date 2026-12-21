
## 2r-8hpw (claude), 2026-12-20 00:43:12

# 0x1407189B0

Protobuf-lite ByteSizeLong of a message {+0x08 unknown-fields pointer, +0x10 has bits, +0x14 cached size, +0x18
int32, +0x20 uint32}: bit0 and bit2 cost 2 bytes each, bit1 1 + Int32Size(+0x18), bit3 1 + VarintSize32(+0x20); the
unknown fields' size (0x140A6CFB0, `Size(&pUnknown)`) when present; caches it and returns total + VarintSize32(total).

candidate.cpp has the logic and the same block shapes, but the original keeps the running total in r8 and the
message in r10 (and the constants 1 and 2 in r11/r9) across the call to 0x140A6CFB0: LTCG knew that callee leaves
those registers alone. 0x140A6CFB0 is classed as runtime here (no body to define in the unit as a static noinline
function), so a standalone unit saves rbx/rsi/rdi/r14/r15 instead. Parked per MATCHING_LESSONS ("A value kept in
r10/r11 across a call").

## 2r-9zy1 (claude), 2026-12-21 21:58:28Z

# 0x1407189B0

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF MessageSizeNoVirtual: 1 byte(s) differ, first at +0x8b: ours 1c 3d 80 00 00 00 73 05 / original 20 3d 80 00 00 00 73 05 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllo
- ipra: DIFF MessageSizeNoVirtual: 1 byte(s) differ, first at +0x8b: ours 1c 3d 80 00 00 00 73 05 / original 20 3d 80 00 00 00 73 05 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllo
- pbsize: NODRAFT 0x1407189B0 is not slot 8 of a message vtable
