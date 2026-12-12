
## 2r-ri6x (claude), 2026-12-12 22:05:32

Owner/entry id check: entry = pSource->pEntry (+0x18), else the global default's (g 0x141E0F938 -> +0x18); if
entry->nId (+0x18) == pOwner->nId (+0x2C0): clear nId and clear bit 0 of the dword at +0x2B8.

Everything matches except the order of the last two stores: the original writes `mov dword [rcx+0x2C0],0` first
and `and dword [rcx+0x2B8],0xFFFFFFFE` second; ours always emits the `and` first, whatever the source order.
Tried: both statement orders, a 1-bit bitfield (with and without the other 31 bits), int and unsigned flags,
unsigned ids, a ternary for the entry. `if (pOwner->nId == pEntry->nId)` changes the compare form (worse).
Ideas: the two stores may come from an inlined helper of another file (LTCG) or a flags class with operator&=.
