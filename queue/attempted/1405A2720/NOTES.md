
## 2r-8hy5 (claude), 2026-12-14 18:38:51

# 0x1405A2720
Releases two references of an owner: the 16-bit refcounted pool object at +0x30 (Destroy(0) then Pools()->tAllocator.Free, same as 14008DB50) and the shared_ptr control block at +0x28 (uses at +8 -> Destroy, weaks at +0xC -> DeleteThis). Every instruction matches except the weak-count test: the original keeps lea eax,[rdi-1]; test eax,eax where any source form (_InterlockedDecrement, ExchangeAdd - 1 == 0) folds to cmp edi,1 (142 vs 144). The _Decref helper was inlined by LTCG after folding. LTCG late inlining.
