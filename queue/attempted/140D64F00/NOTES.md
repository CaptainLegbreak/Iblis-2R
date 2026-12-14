
## 2r-8hy5 (claude), 2026-12-14 09:23:37

# 140D64F00 callback invoke with weak/strong ref by-value args

Logic is complete: copies the weak ref at 0x10 (weak count +0xC, lock xadd) and try-locks the ref at 0x20 (cmpxchg loop on uses +8, null pointer on failure) straight into the two by-value argument slots, then calls the function pointer at 0x08 with (nId@0x38, *pValue, strong, weak). Key finding: the 0x20 member's own copy constructor must do the try-lock (a conversion from a weak type makes a temporary plus a movaps copy). Remaining 48 bytes are prologue scheduling: the original loads the callback into rbx first and the weak ref's control block into r8 before rcx is moved to r10. Tried pfn local/no local, init-list vs local-first copy ctor.
