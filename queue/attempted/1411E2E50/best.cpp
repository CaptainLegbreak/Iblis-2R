// 0x00000001411E2E50: writes the optional submessage field 1 (the default instance's child when unset), then the unknown fields.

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
unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0

struct Child_1411E2E50
{
    void* pVtbl;                            // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
};

unsigned char* sub_00000001411A6180(const Child_1411E2E50* pChild, unsigned char* pTarget);   // 0x00000001411A6180

struct Message
{
    void* pVtbl;                            // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
    Child_1411E2E50* pFirst;                // 0x18
};
extern Message* g_0000000141E0FD20;   // 0x0000000141E0FD20

// 0x00000001411E2E50
unsigned char* sub_00000001411E2E50(const Message* pMessage, unsigned char* pTarget)
{
    if (pMessage->nHasBits & 1)
    {
        const Child_1411E2E50* pChild = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FD20->pFirst;
        *pTarget++ = 0x0A;
        unsigned int nSize = pChild->nCachedSize;
        if (nSize < 0x80)
            *pTarget++ = (unsigned char)nSize;
        else
            pTarget = sub_0000000140A6B9B0(nSize, pTarget);
        pTarget = sub_00000001411A6180(pChild, pTarget);
    }
    sub_000000014122C650Inner* pInner = const_cast<sub_000000014122C650Inner*>(&pMessage->tInner);
    if (pInner->pNode && pInner->pNode->p8)
        return (unsigned char*)pInner->Get((sub_000000014122C650Res*)pTarget);
    return pTarget;
}
