extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
struct BitSet_140A38590
{
    unsigned long long nApplied;   // 0x00
    unsigned long long nPending;   // 0x08
};
struct Owner_140A38590
{
    char pad0[0x40];
    void* pLink;   // 0x40
    char pad48[0xD8 - 0x48];
    BitSet_140A38590 tFlags;   // 0xD8
};
void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810
void sub_0000000140A39CA0(BitSet_140A38590* pFlags, Owner_140A38590* pOwner, unsigned long nBit);   // 0x0000000140A39CA0
// 0x0000000140A38590
void sub_0000000140A38590(Owner_140A38590* pOwner)
{
    if (pOwner->pLink)
    {
        sub_0000000140A37810((char*)pOwner);
    }
    BitSet_140A38590* pFlags = &pOwner->tFlags;
    unsigned long long nMask = pFlags->nPending;
    while (nMask)
    {
        unsigned long nBit;
        _BitScanForward64(&nBit, nMask);
        nMask &= nMask - 1;
        sub_0000000140A39CA0(pFlags, pOwner, nBit);
    }
    pFlags->nApplied |= pFlags->nPending;
    pFlags->nPending = 0;
}
