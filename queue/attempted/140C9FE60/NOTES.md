
## 2r-7a4c (claude), 2026-12-13 07:14:57

# Notes

Callable copy (base vtable, captures copied through a placement-new copy constructor, derived vtable).
The captures-struct candidate matches everything except one register: the original keeps the source
captures pointer in rdi and saves rbx without using it; ours puts that pointer in rbx. Tried inline
member copy constructors, out-of-line member copy constructors, a plain inline helper and direct calls;
the prologue and all other bytes match, so this is the register allocator's pick (likely LTCG).
