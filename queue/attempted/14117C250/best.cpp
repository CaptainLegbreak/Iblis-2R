// Writes the message's packed repeated 64-bit field 1, then any unknown fields it carries.
struct Node_14117C250
{
    void* p0;
    void* p8;
};

struct Metadata_14117C250
{
    Node_14117C250* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0
unsigned char* sub_0000000140A6BAE0(unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140A6BAE0

struct Message_14117C250
{
    void* pVtbl;                            // 0x00
    Metadata_14117C250 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
    unsigned long long* pValues;            // 0x18
    int nValues;                            // 0x20
    int unk0x24;
    unsigned int nValuesCachedSize;         // 0x28
};

// 0x000000014117C250
unsigned char* sub_000000014117C250(Message_14117C250* pThis, unsigned char* pTarget)
{
    if (pThis->nValues > 0)
    {
        *pTarget++ = 0x0A;
        unsigned int nSize = pThis->nValuesCachedSize;
        if (nSize < 0x80)
            *pTarget++ = (unsigned char)nSize;
        else
            pTarget = sub_0000000140A6B9B0(nSize, pTarget);
    }
    for (int i = 0; i < pThis->nValues; ++i)
        pTarget = sub_0000000140A6BAE0(pThis->pValues[i], pTarget);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        return pThis->tMetadata.Get(pTarget);
    return pTarget;
}
