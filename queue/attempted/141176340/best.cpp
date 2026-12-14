struct Node_141176340
{
    void* p0;
    void* p8;
};

struct Metadata_141176340
{
    Node_141176340* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_141176340
{
    void* pVtbl;
    Metadata_141176340 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned int nCachedSize;       // 0x14
    unsigned int nField1;           // 0x18
    unsigned int nField2;           // 0x1C
    int nField3;                    // 0x20
};

unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6C720
unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140719C70

// 0x0000000141176340
unsigned char* sub_0000000141176340(Message_141176340* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
        pOut = sub_0000000140A6C720(1, pThis->nField1, pOut);
    if (pThis->nHasBits >> 1 & 1)
        pOut = sub_0000000140A6C720(2, pThis->nField2, pOut);
    if (pThis->nHasBits >> 2 & 1)
        pOut = sub_0000000140719C70(3, pThis->nField3, pOut);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
