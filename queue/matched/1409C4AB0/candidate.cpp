extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)

struct DirtyMask_1409C4AB0
{
    unsigned long long nApplied;            // 0x00
    unsigned long long nPending;            // 0x08
};

void sub_00000001409C4B20(char* pThis);   // 0x00000001409C4B20
void sub_00000001409C6D00(DirtyMask_1409C4AB0* pMask, char* pOwner, unsigned long long nSlot);   // 0x00000001409C6D00

// Flushes the owner when it has queued work, then applies every pending slot of the mask at +0x150 in bit order,
// folds them into the applied bits and clears the pending ones.
// 0x00000001409C4AB0
void sub_00000001409C4AB0(char* pThis)
{
    if (*(void**)(pThis + 0x40))
        sub_00000001409C4B20(pThis);
    DirtyMask_1409C4AB0* pMask = (DirtyMask_1409C4AB0*)(pThis + 0x150);
    for (unsigned long long nBits = pMask->nPending; nBits; )
    {
        unsigned long nSlot;
        _BitScanForward64(&nSlot, nBits);
        nBits &= nBits - 1;
        sub_00000001409C6D00(pMask, pThis, nSlot);
    }
    pMask->nApplied |= pMask->nPending;
    pMask->nPending = 0;
}
