
## 2r-7a4c (claude), 2026-12-13 06:57:01

# 0x1413E6EA0

String-buffer member destructor (one of a family of identical siblings, vtables 0x1418084xx..0x141808Axx, base
vtable 0x14176C5F0): store own vtable, then `cmp qword [this+18h],0; jl` (capacity top bit = not owned), read the
data pointer into rbx, GetAllocator() (0x140BB4BD0), Free(data), store the base vtable.
Written with marked vtable globals, the bytes match except that MSVC hoists the capacity compare above the vtable
store (90 vs 90 bytes, reloc mismatch at +0xE). A volatile store plus volatile read keeps the order but splits the
compare into mov/test/js (92 B). A cast store doesn't help. Probably needs a real class pair (vptr stores are not
reordered), with the vtables placed by marked virtuals as docs/MATCHING_LESSONS.md describes for formula contexts.
Related open family: MATCHING_LESSONS "cmp qword [cap], 0; jl" (0x1415AD430).
