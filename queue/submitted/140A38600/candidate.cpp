extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
struct BitSet_140A38600
{
    unsigned long long nApplied;   // 0x00
    unsigned long long nPending;   // 0x08
};
struct Owner_140A38600
{
    char pad0[0x40];
    void* pLink;   // 0x40
    char pad48[0x150 - 0x48];
    BitSet_140A38600 tFlags;   // 0x150
};
void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810
void sub_0000000140A39F50(BitSet_140A38600* pFlags, Owner_140A38600* pOwner, unsigned long nBit);   // 0x0000000140A39F50
// 0x0000000140A38600
void sub_0000000140A38600(Owner_140A38600* pOwner)
{
    if (pOwner->pLink)
    {
        sub_0000000140A37810((char*)pOwner);
    }
    BitSet_140A38600* pFlags = &pOwner->tFlags;
    unsigned long long nMask = pFlags->nPending;
    while (nMask)
    {
        unsigned long nBit;
        _BitScanForward64(&nBit, nMask);
        nMask &= nMask - 1;
        sub_0000000140A39F50(pFlags, pOwner, nBit);
    }
    pFlags->nApplied |= pFlags->nPending;
    pFlags->nPending = 0;
}
