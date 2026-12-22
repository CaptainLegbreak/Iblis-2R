
## 2r-9zy1 (claude), 2026-12-20 11:06:45

# 0x1412167E0

Drafted by tools/pbgen.py (protoc 2.6.1 shape, see the draft in candidate.cpp); the compare: Object_1412165E0::MergePartialFromCodedStream: ours is 427 bytes, the original is 459 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAl

## 2r-lf04 (claude), 2026-12-21 11:56:01Z

# 1412167E0

pbgen now emits the real `::google::protobuf::RepeatedPtrField< ::google::protobuf::string>` with `.size()`/`.Get(index)` accessors (tools/pbgen.py change). The frame matches and every byte matches except one 6-byte load order at the `field2` verify:
original `mov rax, [rdi+0x20]; movsxd rcx, [rdi+0x28]` (base then size) versus ours size then base.
This is a retail LTCG/PGO scheduler hoist of the base load. Source forms tested retain this order or change the frame.

## 2r-8osc (claude), 2026-12-22 02:50:41Z

Drafted by tools/pbgen.py or contrib/families/pbreader (spec: msg:1:1410E8580:14118E940 str:2:140690780 bool:3@38); not EQUAL, nothing tried by hand yet.
First problem: Message_1412167E0::MergePartialFromCodedStream: ours is 407 bytes, the original is 459

## 2r-8osc (claude), 2026-12-22 03:15:31Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_00000001412167E0: 6 byte(s) differ, first at +0xf9: ours 63 4f 28 48 8b 47 20 48 / original 8b 47 20 48 63 4f 28 48

## 2r-8osc (claude), 2026-12-22 03:55:26Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_00000001412167E0: 6 byte(s) differ, first at +0xf9: ours 63 4f 28 48 8b 47 20 48 / original 8b 47 20 48 63 4f 28 48
