struct Node_141184FA0
{
    void* p0;
    void* p8;
};

struct Metadata_141184FA0
{
    Node_141184FA0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_141184FA0
{
    void* pVtbl;
    Metadata_141184FA0 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned int nCachedSize;       // 0x14
    int nField1;           // 0x18
    int nField2;           // 0x1C
    long long nField3;              // 0x20
};

unsigned char* sub_0000000140711FE0(int nField, long long nValue, unsigned char* pTarget);   // 0x0000000140711FE0
unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140719C70

// 0x0000000141184FA0
unsigned char* sub_0000000141184FA0(Message_141184FA0* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
        pOut = sub_0000000140719C70(1, pThis->nField1, pOut);
    if (pThis->nHasBits >> 1 & 1)
        pOut = sub_0000000140719C70(2, pThis->nField2, pOut);
    if (pThis->nHasBits >> 2 & 1)
        pOut = sub_0000000140711FE0(3, pThis->nField3, pOut);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
