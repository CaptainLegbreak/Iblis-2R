
## 2r-l32k (claude), 2026-12-24 08:17:32Z

The right content and length (496 bytes, 134 instructions). What is left is registers in the two inlined removals: the original keeps the world in
rbp, the array's end in rdi, the entry in rbx and the key in r8 both times; the best form here has r14 for the world and rdx/rax for the key.
- The removal is the body of 0x14008F610, inlined at 0x48 and 0x5A8 (calls at 0x08 and 0x28).
- Written with that body as it stands, everything shifts (508 bytes, owner in rdi). A find_if with a lambda that holds the key's address, the removal taking
  the key by value in the first and by `void* const&` in the second, gives 496 bytes and the owner in rsi.
- No effect: one or two variables for the world, const, member functions of the array or the world, handle objects with their own `this`, the loop's form,
  how the last entry is worked out. About 900 variants by machine.
