struct Node_141294230
{
    void* p0;
    void* p8;
};

struct Metadata_141294230
{
    Node_141294230* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_141294230
{
    void* pVtbl;
    Metadata_141294230 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned int nCachedSize;       // 0x14
    bool bField1;                   // 0x18
    int nField2;                    // 0x1C
};

unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80
unsigned char* sub_0000000140A6BAE0(long long nValue, unsigned char* pTarget);   // 0x0000000140A6BAE0
unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0

// 0x0000000141294230
unsigned char* sub_0000000141294230(Message_141294230* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
        pOut = sub_000000014071CC80(1, pThis->bField1, pOut);
    if (static_cast<bool>((pThis->nHasBits >> 1) & 1))
    {
        long long nValue = pThis->nField2;
        *pOut = 0x10;
        unsigned char* p = pOut + 1;
        if (nValue < 0)
            pOut = sub_0000000140A6BAE0(nValue, p);
        else if (static_cast<unsigned int>(nValue) < 0x80)
        {
            *p = static_cast<unsigned char>(nValue);
            pOut = p + 1;
        }
        else
            pOut = sub_0000000140A6B9B0(static_cast<unsigned int>(nValue), p);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
