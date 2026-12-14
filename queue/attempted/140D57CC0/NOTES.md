
## 2r-7a4c (claude), 2026-12-14 00:32:19

Destructor (no vtable): drops the shared reference at +0x20/+0x28 (_Decref: Destroy, then the weak count), then the
weak reference at +0x10/+0x18.
Ours is 115 vs 117 and differs only in the final weak decrement: the original keeps the decremented value
(`lock xadd [rcx+0xc],edi; lea eax,[rdi-1]; test eax,eax`), ours folds it to `cmp edi,1`. Tried
_InterlockedExchangeAdd == 1 and _InterlockedDecrement == 0 for every count. Same open lea-form family as
140856B60, 1415DADD0, 140C3BB30. In both 140856B60 and this one the lea form sits where the -1 register dies in the
xadd, and the earlier decrements in the same function use `mov eax,edi; xadd; cmp eax,1`.
