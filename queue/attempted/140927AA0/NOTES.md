
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 07:22:13Z

# 0x140927AA0 — lane 4 (2r-l4k9), released

Handler dispatch: key = 0x140922260(arg); look the key up in the uint hash table at +0x60 (MurmurHash3 finalizer,
as in the matched 0x14138FA90); the node's value at +0x10 is a tagged small-buffer callable (bit 0 = on the heap);
if it is non-null, call its slot 1 with (arg, value by const&). best.cpp is the right size, 5 bytes off: only the
two saved registers for this and the argument are swapped (original rbx = this, rdi = arg; ours the other way).
What got it from 210 to 228 bytes: the value copied into a local just before the call (it reuses the r8 home
slot), the heap bit read once, and the lookup through a table pointer or a table member. Tried for the swap:
callee as a member of the argument, the argument by reference, copies of this and the argument.
