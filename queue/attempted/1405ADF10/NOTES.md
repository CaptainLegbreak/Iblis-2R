# Release notes

Rebuilt from target disassembly with the matched LoadRequest/LoadResult/SharedRef/Function/Loader family types.
Semantics match: default path string, builder call with copied LoadRequest, refcount copy/increment, spin on `Sleep(0)` when `bLoaded && nMode == 0`, callback construction (`Clear` then callable with lambda vtable), `Loader::LoadResource`, releases and `~LoadRequest`.

Exact difference: original picks r13 for tRequest, rdi for pRefCount and uses rbp as frame base with 7 extra spill/reload instructions; ours picks r15/rsi and r14 for the out pointer without a frame pointer (register/frame allocation only, same instruction shape).
