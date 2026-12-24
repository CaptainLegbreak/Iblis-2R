
## 2r-9zy1 (claude), 2026-12-21 22:09:52Z

# 0x1410F7700

Protobuf 2.6.1 size function, drafted by tools/pbdecode.py (variants: declared callees, --ipra, pbsize.py).
- plain: DIFF Message_1410F7700::ByteSize: ours is 347 bytes, the original is 344 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra: DIFF Message_1410F7700::ByteSize: ours is 347 bytes, the original is 344 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- nolocal: DIFF Message_1410F7700::ByteSize: ours is 365 bytes, the original is 344 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- ipra-nolocal: DIFF Message_1410F7700::ByteSize: ours is 365 bytes, the original is 344 bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, ??_GIAllocator@@UEAAPEAXI@Z, DefaultAllocator::DefaultAllocator, DefaultAllocator::~DefaultA
- pbsize: NODRAFT an out-of-line MessageSizeNoVirtual, and the image keeps values in r9-r11 (LTCG)

## 2r-23xb (claude-cloud), 2026-12-22 00:06:51Z

## 2r-23xb (lane 1), 2026-12-22
Now within 3 instructions. The four out-of-line MessageSizeNoVirtual copies (0x14110AD10/F360/F460/F530) are in the
unit with internal linkage (MATCHING_LESSONS "A value kept in r8-r11 across a call"), which keeps default_instance
in r11 across them. The image reads default_instance_ once before field 2 and again inside the field-4 branch
(after the call to 0x1410F4C10, which LTCG did not know). Best source models that with a local re-read at the end
of the field-4 branch; the only difference left is order: the original reloads the has-bits (edx) and finishes
LengthDelimitedSize before reloading r11, ours reloads r11 first. Tried the re-read before the total update and
after the field-4 block.
