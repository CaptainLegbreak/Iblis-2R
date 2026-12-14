// 0x0000000141248D40: writes a nested message (tag 0x12): its cached size, two optional fields, then its unknown fields.

struct sub_000000014122C650Node
{
    void* p0;
    void* p8;
};

struct sub_000000014122C650Res
{
    void* p0;
    void* p8;
};

struct sub_000000014122C650Inner
{
    sub_000000014122C650Node* pNode;
    sub_000000014122C650Res* Get(sub_000000014122C650Res* pOut);   // 0x0000000140A6CCA0
};

sub_000000014122C650Res* sub_0000000140711FE0(int nField, void* pSource, sub_000000014122C650Res* pOut);   // 0x0000000140711FE0
sub_000000014122C650Res* sub_0000000140719C70(int nField, int nValue, sub_000000014122C650Res* pOut);   // 0x0000000140719C70
unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0

struct Message_141248D40
{
    void* pVtbl;                            // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
    void* pFirst;                           // 0x18
    int nSecond;                            // 0x20
};

// 0x0000000141248D40
unsigned char* sub_0000000141248D40(int nField, const Message_141248D40* pMessage, unsigned char* pTarget)
{
    *pTarget++ = 0x12;
    unsigned int nSize = pMessage->nCachedSize;
    if (nSize < 0x80)
        *pTarget++ = (unsigned char)nSize;
    else
        pTarget = sub_0000000140A6B9B0(nSize, pTarget);
    if (pMessage->nHasBits & 1)
        pTarget = (unsigned char*)sub_0000000140711FE0(1, pMessage->pFirst, (sub_000000014122C650Res*)pTarget);
    if ((pMessage->nHasBits >> 1) & 1)
        pTarget = (unsigned char*)sub_0000000140719C70(2, pMessage->nSecond, (sub_000000014122C650Res*)pTarget);
    sub_000000014122C650Inner* pInner = const_cast<sub_000000014122C650Inner*>(&pMessage->tInner);
    if (pInner->pNode && pInner->pNode->p8)
        return (unsigned char*)pInner->Get((sub_000000014122C650Res*)pTarget);
    return pTarget;
}
