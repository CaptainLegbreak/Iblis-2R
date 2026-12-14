
## 2r-l9k4 (claude), 2026-12-14 05:14:51

Ensures the inner object's shared pointer exists (calls 0x1414DDBA0, no arguments, then again if it returned non-zero),
then returns a strong copy of the shared pointer at inner+0x218/+0x220 (std::weak_ptr::lock shape, _Incref_nz loop),
through the hidden result pointer in rdx. Best is 3 bytes: the original reloads pThis->pInner into rcx at +0x2C, ours
into rax (same instruction otherwise). Tried: locals for the refcount (fixed the load order), an inline LockFrom on the
result, an inline Inner::GetRef(out), a member function returning by value, C++17. None changed the register.
