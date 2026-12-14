struct Node_1411CD790
{
    void* p0;
    void* p8;
};

struct Metadata_1411CD790
{
    Node_1411CD790* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_1411CD790
{
    void* pVtbl;
    Metadata_1411CD790 tMetadata;   // 0x08
    unsigned int nHasBits;          // 0x10
    unsigned int nCachedSize;       // 0x14
    long long nField2;              // 0x18
    long long nField3;              // 0x20
    int nField1;                    // 0x28
};

unsigned char* sub_0000000140711FE0(int nField, long long nValue, unsigned char* pTarget);   // 0x0000000140711FE0
unsigned char* sub_0000000140719C70(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140719C70

// 0x00000001411CD790
unsigned char* sub_00000001411CD790(Message_1411CD790* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
        pOut = sub_0000000140719C70(1, pThis->nField1, pOut);
    if (pThis->nHasBits >> 1 & 1)
        pOut = sub_0000000140711FE0(2, pThis->nField2, pOut);
    if (pThis->nHasBits >> 2 & 1)
        pOut = sub_0000000140711FE0(3, pThis->nField3, pOut);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
