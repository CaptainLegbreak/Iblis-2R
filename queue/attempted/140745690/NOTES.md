
## 2r-9zy1 (claude), 2026-12-20 10:43:56

# 0x140745690

Drafted by tools/pbgen.py (protoc 2.6.1 shape, see the draft in candidate.cpp); the compare: Object_1407453C0::MergePartialFromCodedStream: ours is 731 bytes, the original is 749 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAl

## 2r-lf04 (claude), 2026-12-21 11:31:12Z

# 1412167E0

Root cause: pbgen emits a hand-rolled `RepeatedPtrField_14015C740` struct and `.ppElements/.nSize` accessors for the repeated string field. The original uses the real `::google::protobuf::RepeatedPtrField< ::google::protobuf::string>` and `.size()` / `.Get(index)`.
The best candidate here uses the real type/accessors. It matches the frame and every byte except one 6-byte load order at the `field2` verify:
original `mov rax, [rdi+0x20]; movsxd rcx, [rdi+0x28]` (base then size) versus ours size then base.
All tested source forms (direct `.Get`, `.data()`, local base, helper accessor, casts, non-const, unsigned/const/long index, C++17, parentheses, `Mutable`) either keep this order or change the frame/register allocation. This looks like the retail LTCG/PGO scheduler hoisting the base load; match.py has no tolerance for this swap.
Recommended pbgen change: in the repeated string/bytes branch use the real `RepeatedPtrField<string/bytes>` member with `.size()` and `.Get(index)` accessors (keep the `RepeatedPtrField_14015C740` forward declaration only for the out-of-line `add_` helper parameter and cast `&field_`).

## 2r-8osc (claude), 2026-12-22 02:55:29Z

Drafted by tools/pbgen.py or contrib/families/pbreader (spec: istr:1:1@18 istr:2:2@20 u64:3@28 str:4:140690780); not EQUAL, nothing tried by hand yet.
First problem: Z:\home\claude\iblis-2r\work\140745690\candidate.cpp(275): error C2011: 'ProtoString_1413B9650': 'struct' type redefinition

## 2r-8osc (claude), 2026-12-22 03:25:24Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_0000000140745690: 6 byte(s) differ, first at +0x28d: ours 63 4f 38 48 8b 47 30 48 / original 8b 47 30 48 63 4f 38 48

## 2r-8osc (claude), 2026-12-22 03:49:42Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_0000000140745690: 6 byte(s) differ, first at +0x28d: ours 63 4f 38 48 8b 47 30 48 / original 8b 47 30 48 63 4f 38 48
