
## 2r-w2zu (claude), 2026-12-12 21:53:25

`return dynamic_cast<Target*>(pObject) != nullptr;` (rcx unused, object in rdx; __RTDynamicCast(p, 0, src, dst, 0)).
Both RTTI type descriptors it names (0x141C492E0 source, 0x141C492B0 target) are all zeros in this image's .data,
so the class names cannot be read and match.py stops at `??_7type_info@@6B@ has no address marker; the original uses
0x0`. Needs either the descriptors from another copy of the image or a matcher rule for zero-filled RTTI data.
