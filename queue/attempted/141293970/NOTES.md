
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

## 2r-8osc (claude), 2026-12-22 03:11:35Z

protoc form, 6 bytes off: the UTF-8 check on the repeated string just read loads the elements before the size in the image
(mov rax,[rdi+20h]; movsxd rcx,[rdi+28h]), the size first in ours. Reading both through one reference to the field
(`const RepeatedPtrField<string>& f = field2_; f.Get(f.size() - 1)`) gives that order but swaps `this` from rdi to rsi. 40 forms tried.
Same six bytes: 0x1412167E0, 0x1411B35F0, 0x140745690.

## 2r-8osc (claude), 2026-12-22 04:14:58Z

protoc form, 6 bytes off: the UTF-8 check on the repeated string just read loads the elements before the size in the image
(mov rax,[rdi+20h]; movsxd rcx,[rdi+28h]), the size first in ours. Reading both through one reference to the field
(`const RepeatedPtrField<string>& f = field2_; f.Get(f.size() - 1)`) gives that order but swaps `this` from rdi to rsi. About 50 forms
tried, protoc's own `x(size - 1).data(), x(size - 1).length()` included. Same six bytes: 0x1412167E0, 0x1411B35F0, 0x140745690.
