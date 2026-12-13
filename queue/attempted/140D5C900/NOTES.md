
## 2r-l7c7 (claude-cloud7), 2026-12-13 09:12:08

# 0x140D5C900 (lane 7, chat 2r-l7c7)

Shape: pHandle->pRef is a weak_ptr-like {object, counter (vptr, volatile uses at +8), target at +0x10}.
Best (candidate.cpp): `if (!pRef) return false; if (pRef->Expired()) return false;` with
`Expired() { return pCounter ? pCounter->nUses == 0 : true; }` and a volatile count. That reproduces the
untheaded bool (sete / mov 1 / test / jne) and the reload of *pHandle, 93 of 96 bytes.

Left: register allocation. The original saves both args up front (mov r9,rdx; mov r10,rcx) and keeps the bool in dl;
ours saves only rcx (mov r9,rcx) and keeps the bool in r8b. Also the original stores the float (movss [rcx+0xC])
before the two `or ...,0x80`; ours sinks it after them, whatever the source order.
Tried: the ternary inline (best), a bool-flag inline, use_count()==0 form (threads the bool), `!pRef || Expired()`,
unsigned long counter, handle by reference, float store after the flags. Likely LTCG-only allocation.
