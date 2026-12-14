
## 2r-l6q7 (claude), 2026-12-14 20:11:58

Weak reference lock (MSVC-style _Incref_nz, then read obj->n8, then _Decref/_Decwref through vtable slots 0x10/0x18).
best.cpp matches the lock loop (do/while that re-reads nUses, `mov rdx,rcx` copy) and the body. Two differences left:
1) the original saves rbx at entry+0x18 and rsi at entry+0x10 (one home slot higher than ours, rcx's home unused):
   tried an unused second parameter and passing the weak pair by value; neither moved the saves.
2) the weak-count release is `lock xadd [rbx+0xC],esi; lea edx,[rsi-1]; test edx,edx` in the original, ours
   `cmp esi,1`: tried _InterlockedDecrement()==0 and _InterlockedExchangeAdd(-1)-1==0.
