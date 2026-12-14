// 0x000000014129A1E0  serializes a message to an array: optional sub-message (field 1, the default instance's
// when unset), optional enum (field 2), optional length-delimited sub-message (field 3), then unknown fields.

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

struct Child_14129A1E0
{
    char unk0x00[0x3C];
    unsigned int nCachedSize;               // 0x3C
};

struct Object_14129A500
{
    void* pVtbl;                            // 0x00
    sub_000000014122C650Inner tInner;       // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
    void* pFirst;                           // 0x18
    Child_14129A1E0* pThird;                // 0x20
    int nSecond;                            // 0x28
};

extern Object_14129A500* g_0000000141E10438;   // 0x0000000141E10438

unsigned char* sub_000000014118EFD0(int nField, void* pMessage, unsigned char* pTarget);   // 0x000000014118EFD0
unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140719C70
unsigned char* sub_000000014129C0B0(Child_14129A1E0* pMessage, unsigned char* pTarget);   // 0x000000014129C0B0

// 0x000000014129A1E0
unsigned char* sub_000000014129A1E0(Object_14129A500* pMessage, unsigned char* pTarget)
{
    if ((bool)(pMessage->nHasBits & 1))
    {
        void* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E10438->pFirst;
        pTarget = sub_000000014118EFD0(1, pFirst, pTarget);
    }
    if ((bool)((pMessage->nHasBits >> 1) & 1))
        pTarget = sub_0000000140719C70(2, pMessage->nSecond, pTarget);
    if ((bool)((pMessage->nHasBits >> 2) & 1))
    {
        Child_14129A1E0* pThird = pMessage->pThird ? pMessage->pThird : g_0000000141E10438->pThird;
        *pTarget++ = 0x1A;
        unsigned int nSize = pThird->nCachedSize;
        if (nSize < 0x80)
            *pTarget++ = (unsigned char)nSize;
        else
            pTarget = sub_0000000140A6B9B0(nSize, pTarget);
        pTarget = sub_000000014129C0B0(pThird, pTarget);
    }
    sub_000000014122C650Inner* pInner = &pMessage->tInner;
    if (pInner->pNode && pInner->pNode->p8)
        return (unsigned char*)pInner->Get((sub_000000014122C650Res*)pTarget);
    return pTarget;
}
