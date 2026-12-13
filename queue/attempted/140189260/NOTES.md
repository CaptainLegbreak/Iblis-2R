
## 2r-8hpw (claude), 2026-12-13 00:08:07

# 0x140189260

shared_ptr release through `rdx` (rcx unused): `rep = p->pRep; if (rep && xadd(&rep->nUses,-1) == 1) { rep->Destroy() (vtable +0x10);
if (weak count reaches 0) rep->DeleteThis() (+0x18); }`.

Only residue (76 vs 78 bytes): the original tests the weak count as `lock xadd [rbx+0xc],edi; lea eax,[rdi-1]; test eax,eax`
(the new value, not folded); every form I tried folds it to `cmp edi,1`: `_InterlockedDecrement(...) == 0`,
the same through `reinterpret_cast<volatile long*>` on an `unsigned long` field, `_InterlockedExchangeAdd(...,-1) - 1 == 0`,
and a named local. Probably std::atomic's `operator--` or another wrapper the optimiser cannot see through; same open
family as the weak-reference park at 0x14034BA80 in MATCHING_LESSONS.
