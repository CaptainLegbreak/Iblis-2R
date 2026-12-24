extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
struct BitSet_1409C5910
{
    unsigned long long nApplied;   // 0x00
    unsigned long long nPending;   // 0x08
};
struct Owner_1409C5910
{
    char pad0[0x40];
    void* pLink;   // 0x40
    char pad48[0x150 - 0x48];
    BitSet_1409C5910 tFlags;   // 0x150
};
void sub_00000001409C4B20(char* pOuter);   // 0x00000001409C4B20
void sub_00000001409C7260(BitSet_1409C5910* pFlags, Owner_1409C5910* pOwner, unsigned long nBit);   // 0x00000001409C7260
// 0x00000001409C5910
void sub_00000001409C5910(Owner_1409C5910* pOwner)
{
    if (pOwner->pLink)
    {
        sub_00000001409C4B20((char*)pOwner);
    }
    BitSet_1409C5910* pFlags = &pOwner->tFlags;
    unsigned long long nMask = pFlags->nPending;
    while (nMask)
    {
        unsigned long nBit;
        _BitScanForward64(&nBit, nMask);
        nMask &= nMask - 1;
        sub_00000001409C7260(pFlags, pOwner, nBit);
    }
    pFlags->nApplied |= pFlags->nPending;
    pFlags->nPending = 0;
}
