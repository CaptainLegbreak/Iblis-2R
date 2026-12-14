
## 2r-l7qx (claude), 2026-12-14 05:13:51

weak_ptr::lock-style copy of the object/counts pair at +0x1F8/+0x200 of pOwner->pSource (+0x18), after calling
0x1414DDBA0 twice when the object is missing. Everything matches except one register: after the calls the original
reloads pSource into rcx (`mov rcx,[rdi+0x18]; mov rdx,[rcx+0x200]; mov rax,[rcx+0x1f8]`), ours into rax. Tried: plain
member reads, a Source* local, loading the object before the counts, the lock as an inline free function and as an
inline const member of Source. None moved it. Next ideas: a real shared_ptr/weak_ptr class pair with the
`_Construct_from_weak` shape, or the first test written through a getter.
