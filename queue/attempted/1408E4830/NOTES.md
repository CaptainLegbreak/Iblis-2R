
## 2r-pty9 (claude), 2026-12-12 23:16:44

Builds a type-erased callable in place: storage qword zeroed then the key's looked-up value stored in its low part, invoker function at +0, sub_14005F410 (empty function) as manager at +0x18, a type-info-like pointer from a call at +0x20. Our code stores each function address right after loading it; the original loads the invoker address into rcx between the two storage stores and the manager address before storing either. Tried plain stores, locals, a static init table, the storage through a pointer, and a constructor.
