
## 2r-5d28 (claude), 2026-12-20 00:28:48

# 1405C77F0 notes

Best: best.cpp, same size (261), 55 bytes differ in one window around the allocation call.

- In-place copy of a record: a small array with four inline 20-byte elements (capacity word top bit = inline,
  0x8000000000000004 at start), moved to the heap through sub_140BB4BD0()->Alloc(n*20, 16) when the source has
  more than four, then the trailing int at +0x68. First argument unused.
- Needed to line up: compute the end pointer before the begin pointer (fixes `lea rsi,[rbx+rcx]`), and copy
  through one source pointer plus a dest-minus-source byte offset inside `if (begin != end) do {...} while`
  (gives `sub r9, rbx` after the empty check).
- Left: the original sets up the call as `mov rcx,rax; lea rdx; shl; mov r8d,16; mov rax,[rax]; call [rax+8]`.
  Ours loads the vtable into r9 and puts `mov r8d,16` before `mov rcx,rax`, which also changes the prologue
  (we save rbx at [rsp+8]). Same with a virtual interface, a function-pointer table, an inline Allocate helper,
  a local for the byte count, or re-reading pDst->pData.
