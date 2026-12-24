
## 2r-9zy1 (claude), 2026-12-21 22:08:37Z

# 0x1410F9A60

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF Message_1410F9A60::ByteSize: 25 byte(s) differ, first at +0x320: ours 4c 01 00 00 8b c1 c1 e8 / original 4b 01 00 00 8b c1 c1 e8 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, De
- ipra: DIFF Message_1410F9A60::ByteSize: 25 byte(s) differ, first at +0x320: ours 4c 01 00 00 8b c1 c1 e8 / original 4b 01 00 00 8b c1 c1 e8 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, De
- pbsize: NODRAFT no class for the parser 0x1410F86E0: call at 0x14117D026 to 0x1409F1520: a field kind pbgen does not know yet

## 2r-8osc (claude), 2026-12-22 02:30:27Z

tools/pbdecode.py drafts this function, but no mode of it is EQUAL. Closest result: Message_1410F9A60::ByteSize: 25 byte(s) differ, first at +0x320: ours 4c 01 00 00 8b c1 c1 e8 / original 4b 01 00 00 8b c1 c1 e8
Nothing was tried by hand; best.cpp is the closest draft.
