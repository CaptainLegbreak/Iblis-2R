
## 2r-7a4c (claude), 2026-12-14 00:22:26

Destructor: vtable store, drops the weak reference at +0x40 (weak count -1, DeleteThis on the last), then the shared
reference at +0x18 (_Decref: Destroy on the last use, then _Decwref).
Ours is 2 bytes short (115 vs 117) and differs only in the weak-count test after Destroy: the original keeps the
decremented value (`lock xadd [rbx+0xc], edi; lea eax,[rdi-1]; test eax,eax`), ours folds to `cmp edi,1`.
Tried _InterlockedDecrement == 0 / !Decrement / ExchangeAdd - 1 == 0, and member _Decref/_Decwref helpers.
Same open lea-form family as 1415DADD0, 140C3BB30, 140189260.
