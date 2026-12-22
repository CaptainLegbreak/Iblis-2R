
## 2r-7a4c (claude), 2026-12-22 06:20:02Z

# 0x140D25B60 (Element::SetState: new state, notify listeners through a callable, update self or child)

candidate.cpp is the same size; only store scheduling differs (about 10 lines in the middle).

- g_14179D010 is not a type id: it is the vtable of a 3-value callable (see matched 0x140D27ED0, whose base vtable is
  g_141717548). The "event" is {vptr, 24-byte capture of the state args}, handed to virtual slot 0x78.
- Computing the three flags into locals and building the callable inside an inline helper gives the right size and the
  tail `jmp [rax+0x20]` (cmp.sh shows ours as `rex.w jmp`; that is only the two disassemblers).
- Left: the original stores args byte +2 (state) before +3 (handled), and stores the vptr after the capture's loads but
  before its stores (lea rcx early, `mov [rsp+38h],rcx` late). Ours stores +3 first, and the vptr either first
  (plain member) or after the capture stores (volatile, as in this candidate). Tried: aggregate init, a constructor
  in the original's store order, a temporary args object, vptr assigned before the copy.
- Likely needs the real polymorphic callable (compiler-written vptr: base vptr store dead, derived store at its place);
  the vtable would have to be compared at its address with its virtuals defined (MATCHING_LESSONS ~751).
