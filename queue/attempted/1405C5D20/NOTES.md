
## 2r-8hy5 (claude), 2026-12-20 22:43:58

# 1405C5D20
Copy constructor: int, intrusive shared ref (AddRef at +0xC4), 16 bytes POD, a weak ref {object, control} copied
as "lock if alive else null" (CAS loop on control+8), a qword, then a small vector with 8 inline 16-byte weak refs
(capacity word 0x8000000000000008 = not owned | 8; heap via sub_140BB4BD0 align 16 when n > 8).
Forms that helped: `// iblis: std:c++17` (allocator slot load before the call), the vector ctor setting
capacity, size, then pData in its body (store order), a local copy of the control pointer in the weak-ref copy
(no reload in the CAS loop). Left: 349 vs 365 bytes; the source object stays in rbx in the original (ours r8),
and the element loop addresses the source through the destination (`sub r9, r8; sub r8, rbx`,
`[rax + r9 + 8]`) where ours uses plain src/dst. Index-form loops made it worse. Session time cutoff.
