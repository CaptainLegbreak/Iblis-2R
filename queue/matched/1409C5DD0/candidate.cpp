extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
struct BitSet_1409C5DD0
{
    unsigned long long nApplied;   // 0x00
    unsigned long long nPending;   // 0x08
};
struct Owner_1409C5DD0
{
    char pad0[0x40];
    void* pLink;   // 0x40
    char pad48[0xF8 - 0x48];
    BitSet_1409C5DD0 tFlags;   // 0xF8
};
void sub_00000001409C5EB0(void* pObject);   // 0x00000001409C5EB0
void sub_00000001409C7510(BitSet_1409C5DD0* pFlags, Owner_1409C5DD0* pOwner, unsigned long nBit);   // 0x00000001409C7510
// 0x00000001409C5DD0
void sub_00000001409C5DD0(Owner_1409C5DD0* pOwner)
{
    if (pOwner->pLink)
    {
        sub_00000001409C5EB0(pOwner);
    }
    BitSet_1409C5DD0* pFlags = &pOwner->tFlags;
    unsigned long long nMask = pFlags->nPending;
    while (nMask)
    {
        unsigned long nBit;
        _BitScanForward64(&nBit, nMask);
        nMask &= nMask - 1;
        sub_00000001409C7510(pFlags, pOwner, nBit);
    }
    pFlags->nApplied |= pFlags->nPending;
    pFlags->nPending = 0;
}
