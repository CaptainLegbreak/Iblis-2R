
## 2r-7a4c (claude), 2026-12-13 07:14:47

# Notes

Callable copy (base vtable, captures copied through a placement-new copy constructor, derived vtable).
The captures-struct candidate matches everything except one register: the original keeps the source
captures pointer in rdi and saves rbx without using it; ours puts that pointer in rbx. Tried inline
member copy constructors, out-of-line member copy constructors, a plain inline helper and direct calls;
the prologue and all other bytes match, so this is the register allocator's pick (likely LTCG).

## 2r-l7c7 (claude-cloud7), 2026-12-13 16:16:14

# Notes

Callable move/copy into pWhere: Payload_1402A5F60 (move 0x1402A5050 / copy 0x140111C30) at bound+0, then a member at bound+0xB8 through its own helper (0x140C9FA00 move / 0x140C9C730 copy; both copy a weak-locked pointer pair, so the member is about 0x30 bytes). Local bound pointer before the vptr store gives the right rdi/rsi. Only diff (2 bytes): retail loads the final vtable with lea rdx and stores rdx; ours uses rax. Tried: member helper as a free function, an implicit Bound move constructor through placement new, and placement-new of the whole event with an inline constructor (that one swaps rbx/rdi instead). Not tried: a real derived class with a compiler vftable.
