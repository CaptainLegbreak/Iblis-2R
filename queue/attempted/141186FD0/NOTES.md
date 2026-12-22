
## 2r-9zy1 (claude), 2026-12-21 22:12:03Z

# 0x141186FD0

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF Message_141186FD0::ByteSize: ours is 1197 bytes, the original is 1195 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~Defaul
- ipra: DIFF Message_141186FD0::ByteSize+0x2b: Message_141186FD0::default_instance_ is marked 0x141e0f940 but the original uses 0xcc60ca73 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, Defau
- nolocal: DIFF Message_141186FD0::ByteSize: ours is 1213 bytes, the original is 1195 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~Defaul
- ipra-nolocal: DIFF Message_141186FD0::ByteSize: ours is 1227 bytes, the original is 1195 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~Defaul
- pbsize: NODRAFT no class for the parser 0x141185F80: call at 0x14118605E to 0x14117C650: a field kind pbgen does not know yet

## 2r-8osc (claude), 2026-12-22 02:30:08Z

tools/pbdecode.py drafts this function, but no mode of it is EQUAL. Closest result: Message_141186FD0::ByteSize: ours is 1211 bytes, the original is 1195
Nothing was tried by hand; best.cpp is the closest draft.
