
## 2r-whbo (claude), 2026-12-13 06:59:04

Callable copy into a buffer, sibling of 140C440B0: base vtable 0x141717548, sub_14008D6F0(dst+8, src+8), sub_14005CDA0(dst+0x30, src->p30, src->q38), derived vtable 0x14178C838, return dst.
The original saves rbx without using it and keeps src+8 in rdi (the open "unused rbx save" case, as 14111BFC0); our body is otherwise the same.
