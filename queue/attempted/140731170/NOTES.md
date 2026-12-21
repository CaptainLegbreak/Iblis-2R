
## 2r-9zy1 (claude), 2026-12-21 22:05:35Z

# 0x140731170

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF Message_140731170::ByteSize: ours is 747 bytes, the original is 763 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra: DIFF Message_140731170::ByteSize+0xbd: google::protobuf::io::?A0x14958a6a::CodedOutputStream_VarintSize64 is marked 0x140a6bcc0 but the original uses 0xcb7452be bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_G
- nolocal: DIFF Message_140731170::ByteSize: ours is 786 bytes, the original is 763 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra-nolocal: DIFF Message_140731170::ByteSize: ours is 799 bytes, the original is 763 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- pbsize: NODRAFT no class for the parser 0x1407305B0: call at 0x14073067A to 0x14072F080: a field kind pbgen does not know yet
