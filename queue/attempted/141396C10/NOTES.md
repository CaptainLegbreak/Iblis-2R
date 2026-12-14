
## 2r-8hy5 (claude), 2026-12-14 06:55:33

# 0x141396C10
Locks the owner's weak reference (compare-exchange increment while the use count is non-zero), forwards the two dereferenced values to the target's slot-6 handler, then drops the strong reference (Destroy, then DeleteThis when the weak count falls to zero; written as in 0x140847080). Only 2 bytes differ: the original saves rdi in rdx's home slot ([rsp+0x38]), ours in rcx's ([rsp+0x30]). Tried a fourth unused parameter, reordering the loads, and a member with rvalue-reference parameters. Family: home slot. Released.
