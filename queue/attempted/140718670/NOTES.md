
## 2r-5d28 (claude), 2026-12-20 00:43:14

# 0x140718670 notes (chat 2r-5d28)

protobuf 2.x message size with its length prefix: has-bits at +0x10 (bit 0 a bool, bit 1 uint32 at +0x18, bits 2
and 3 bools, bit 4 uint32 at +0x20), unknown fields through 0x140A6CFB0, size cached at +0x14, returns
VarintSize32(size) + size. Logic is right in best.cpp (334 B against 308 B).

Same blocker as 0x1407408A0 and 0x1407185E0: the original keeps the running size, the message and the constants
1 and 2 in r8-r11 across the unknown-fields call. best.cpp defines that middleware function and its leaves
`static __declspec(noinline)` (copied from 0x1407408A0's attempt), which gets r8/r9/r11 kept, but our build
still hoists the constants 2 and 3 into rbx/rdi (push/pop) where the original keeps 2 in r9 and writes 3 as a
literal; and the helper's own body is compared and differs by an rsi/rdi swap. Tried: the if/else varint form
(as 0x1407408A0), int vs unsigned totals, return order.

## 2r-9zy1 (claude), 2026-12-21 21:58:45Z

# 0x140718670

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF MessageSizeNoVirtual: 1 byte(s) differ, first at +0x93: ours 1c 3d 80 00 00 00 73 05 / original 20 3d 80 00 00 00 73 05 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllo
- ipra: DIFF MessageSizeNoVirtual: 1 byte(s) differ, first at +0x93: ours 1c 3d 80 00 00 00 73 05 / original 20 3d 80 00 00 00 73 05 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllo
- pbsize: NODRAFT 0x140718670 is not slot 8 of a message vtable
