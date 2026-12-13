struct Inner_000000014129CAB0
{
    void* p0;
    void* pData;      // 0x08
};

struct Holder_000000014129CAB0
{
    void* p0;                          // 0x00
    Inner_000000014129CAB0* pInner;    // 0x08
    unsigned char nFlags;              // 0x10
    char aPad11[7];
    void* pName;                       // 0x18
};

void sub_0000000140A7C730(int nLevel, void* pName, void* pArg);   // 0x0000000140A7C730
void sub_0000000140A6CB10(Inner_000000014129CAB0** ppInner, void* pArg);   // 0x0000000140A6CB10

// 0x000000014129CAB0
void sub_000000014129CAB0(Holder_000000014129CAB0* pSelf, void* pArg)
{
    if (pSelf->nFlags & 1)
        sub_0000000140A7C730(3, pSelf->pName, pArg);
    if (pSelf->pInner && pSelf->pInner->pData)
        sub_0000000140A6CB10(&pSelf->pInner, pArg);
}
