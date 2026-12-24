
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:45:38

Wide string-stream destructor with virtual bases. Everything after the head matches.
Remaining diff: original loads pEnd (+0x40) into rdx and computes nUsed before storing the buffer vptr at +0x18, with this kept in rdi; MSVC stores the vptr first and computes in rcx. Reordering the source (nUsed before vptr store, or a member-object Destroy) does not move the store.
