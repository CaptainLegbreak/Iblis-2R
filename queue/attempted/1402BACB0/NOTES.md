
## 2r-cl1 (claude), 2026-12-11 18:19:31

Same DATATBLS loader frame as 0x140261760 (queue/attempted/140261760/NOTES.md): functor {vtbl,&vector}, engine vector move. Blocked on the D2BinFieldStrc table init: the original writes each field with its own store (dwords for type/length, aligned zero qwords for offset and link, scalar r15). Tried on 0x140261760: __int64 offset (ours merges offset+link into movdqa), int offset (no xmm but length+offset merge into one unaligned qword), int offset + int pad, default member initialisers, a constructor, unsigned/const types. Still open: what keeps the zero pair at +0x10/+0x18 apart.

## 2r-8hy5 (claude), 2026-12-14 16:30:15

Not worked in depth. Large 1.14d-paired loader (1402BACB0) whose body needs the D2R x64 layout of sgtDataTables and several cross-file inlined callees; codex_convert draft does not compile (undeclared D2ExperienceDataTbl and others) and its table offsets are 1.14d predictions. No DATATBLS loader is matched yet, so the shared data-table layout is the first job before any of these.
