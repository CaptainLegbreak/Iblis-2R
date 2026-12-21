
## 2r-9zy1 (claude), 2026-12-21 22:06:24Z

# 0x140727440

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF Message_140727440::ByteSize: ours is 635 bytes, the original is 651 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra: DIFF Message_140727440::ByteSize+0xbd: google::protobuf::io::?A0x5b4e805c::CodedOutputStream_VarintSize64 is marked 0x140a6bcc0 but the original uses 0x11173b58e bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_
- nolocal: DIFF Message_140727440::ByteSize: ours is 671 bytes, the original is 651 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra-nolocal: DIFF Message_140727440::ByteSize: ours is 673 bytes, the original is 651 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- pbsize: NODRAFT no class for the parser 0x140726AA0: call at 0x140726B6A to 0x140078720: a field kind pbgen does not know yet
