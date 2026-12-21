
## 2r-9zy1 (claude), 2026-12-21 22:12:45Z

# 0x1411888F0

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF Message_1411888F0::ByteSize+0x29: Message_1411888F0::default_instance_ is marked 0x141e0f930 but the original uses 0x14118891e bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, Defa
- ipra: DIFF Message_1411888F0::ByteSize: ours is 621 bytes, the original is 628 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- nolocal: DIFF Message_1411888F0::ByteSize: ours is 639 bytes, the original is 628 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra-nolocal: DIFF Message_1411888F0::ByteSize: ours is 632 bytes, the original is 628 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- pbsize: NODRAFT no class for the parser 0x1411881D0: call at 0x1411882BD to 0x141171000: a field kind pbgen does not know yet
