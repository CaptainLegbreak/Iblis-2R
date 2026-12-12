
## 2r-uct3 (claude), 2026-12-12 22:43:28

# Atexit free of a global array (capacity sign bit = not owned)

`if (cap < 0) return; void* p = data; GetAllocator()->Free(p);` gives every instruction of the original in order, but MSVC also emits a dead `mov rbx,[rsp+0x20]` before the shared `add rsp,0x28; ret` (5 extra bytes, 63 vs 58). The original has no dead restore.

Tried: if/else, early return, goto, switch, &&-comma, an inline Deallocate helper, an explicit inline destructor, struct-typed and char[] globals, and the movabs bit-test form used by the matched 1415AEB00 (that one keeps the dead restore too, but its original has it as well). Loading the pointer after the call (no rbx) gives 45 bytes.
