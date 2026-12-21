
## 2r-9zy1 (claude), 2026-12-21 22:10:40Z

# 0x140D6ABD0

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF Message_140D6ABD0::ByteSize: ours is 635 bytes, the original is 651 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra: DIFF Message_140D6ABD0::ByteSize+0xbd: google::protobuf::io::?A0xc26b06be::CodedOutputStream_VarintSize64 is marked 0x140a6bcc0 but the original uses 0x111d7ed1e bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_
- nolocal: DIFF Message_140D6ABD0::ByteSize: ours is 671 bytes, the original is 651 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra-nolocal: DIFF Message_140D6ABD0::ByteSize: ours is 673 bytes, the original is 651 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- pbsize: NODRAFT no class for the parser 0x140D6A230: call at 0x140D6A2FA to 0x140D69300: a field kind pbgen does not know yet
