extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
struct BitSet_140A38B30
{
    unsigned long long nApplied;   // 0x00
    unsigned long long nPending;   // 0x08
};
struct Owner_140A38B30
{
    char pad0[0x40];
    void* pLink;   // 0x40
    char pad48[0x170 - 0x48];
    BitSet_140A38B30 tFlags;   // 0x170
};
void sub_0000000140A38BA0(void* pObject);   // 0x0000000140A38BA0
void sub_0000000140A3A440(BitSet_140A38B30* pFlags, Owner_140A38B30* pOwner, unsigned long nBit);   // 0x0000000140A3A440
// 0x0000000140A38B30
void sub_0000000140A38B30(Owner_140A38B30* pOwner)
{
    if (pOwner->pLink)
    {
        sub_0000000140A38BA0(pOwner);
    }
    BitSet_140A38B30* pFlags = &pOwner->tFlags;
    unsigned long long nMask = pFlags->nPending;
    while (nMask)
    {
        unsigned long nBit;
        _BitScanForward64(&nBit, nMask);
        nMask &= nMask - 1;
        sub_0000000140A3A440(pFlags, pOwner, nBit);
    }
    pFlags->nApplied |= pFlags->nPending;
    pFlags->nPending = 0;
}
