
## 2r-9zy1 (claude), 2026-12-20 11:20:16

# 0x141293970

Drafted by tools/pbgen.py (protoc 2.6.1 shape, see the draft in candidate.cpp); the compare: Object_141293790::MergePartialFromCodedStream+0x36: google::protobuf::io::CodedInputStream::ReadTagFallback is marked 0x140a6b080 but the original uses 0x1b7fe2275 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocat

## 2r-lf04 (claude), 2026-12-21 11:55:17Z

# 1412167E0

pbgen now emits the real `::google::protobuf::RepeatedPtrField< ::google::protobuf::string>` with `.size()`/`.Get(index)` accessors (tools/pbgen.py change). The frame matches and every byte matches except one 6-byte load order at the `field2` verify:
original `mov rax, [rdi+0x20]; movsxd rcx, [rdi+0x28]` (base then size) versus ours size then base.
This is a retail LTCG/PGO scheduler hoist of the base load. Source forms tested retain this order or change the frame.

## 2r-8osc (claude), 2026-12-22 02:49:28Z

Drafted by tools/pbgen.py or contrib/families/pbreader (spec: msg:1:14128D920:141295DC0 str:2:140690780); not EQUAL, nothing tried by hand yet.
First problem: Message_141293970::MergePartialFromCodedStream: ours is 290 bytes, the original is 327

## 2r-8osc (claude), 2026-12-22 03:04:36Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_0000000141293970: 6 byte(s) differ, first at +0xe9: ours 63 4f 28 48 8b 47 20 48 / original 8b 47 20 48 63 4f 28 48

## 2r-8osc (claude), 2026-12-22 03:06:40Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_0000000141293970+0x36: google::protobuf::io::CodedInputStream::ReadTagFallback is marked 0x140a6b080 but the original uses 0x1b7fe2275
