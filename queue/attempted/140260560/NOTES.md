
## 2r-cl1 (claude), 2026-12-11 18:19:17

Same DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md): functor {vtbl,&vector}, engine vector move. Blocked on the D2BinFieldStrc table init: the original writes each field with its own store (dwords for type/length, aligned zero qwords for offset and link, scalar r15). Tried on 0x140261760: __int64 offset (ours merges offset+link into movdqa), int offset (no xmm but length+offset merge into one unaligned qword), int offset + int pad, default member initialisers, a constructor, unsigned/const types. Still open: what keeps the zero pair at +0x10/+0x18 apart.
