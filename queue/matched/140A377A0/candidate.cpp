extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)

struct DirtyMask_140A377A0
{
    unsigned long long nApplied;            // 0x00
    unsigned long long nPending;            // 0x08
};

void sub_0000000140A37810(char* pThis);   // 0x0000000140A37810
void sub_0000000140A399F0(DirtyMask_140A377A0* pMask, char* pOwner, unsigned long long nSlot);   // 0x0000000140A399F0

// Flushes the owner when it has queued work, then applies every pending slot of the mask at +0x150 in bit order,
// folds them into the applied bits and clears the pending ones.
// 0x0000000140A377A0
void sub_0000000140A377A0(char* pThis)
{
    if (*(void**)(pThis + 0x40))
        sub_0000000140A37810(pThis);
    DirtyMask_140A377A0* pMask = (DirtyMask_140A377A0*)(pThis + 0x150);
    for (unsigned long long nBits = pMask->nPending; nBits; )
    {
        unsigned long nSlot;
        _BitScanForward64(&nSlot, nBits);
        nBits &= nBits - 1;
        sub_0000000140A399F0(pMask, pThis, nSlot);
    }
    pMask->nApplied |= pMask->nPending;
    pMask->nPending = 0;
}
