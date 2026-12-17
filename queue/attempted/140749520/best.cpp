// Computes the serialized size of a message with five scalar or string fields and one sub-message, caching it.
struct Node_1411E1D40
{
    void* p0;
    void* p8;
};

struct Metadata_1411E1D40
{
    Node_1411E1D40* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct String_140749520
{
    void* pData;
    unsigned int nLength;
};

struct Message_140749520
{
    void* pVtbl;                            // 0x00
    Metadata_1411E1D40 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    String_140749520* pFirstString;         // 0x18
    unsigned int nFirst;                    // 0x20
    unsigned int nSecond;                   // 0x24
    String_140749520* pSecondString;        // 0x28
    String_140749520* pThirdString;         // 0x30
    void* pMessage;                         // 0x38
};

int sub_0000000140A6BCC0(void* pMessage);   // 0x0000000140A6BCC0

static inline int VarintSize(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    return nValue < 0x10000000 ? 4 : 5;
}

static inline int StringSize(const String_140749520* pString)
{
    return VarintSize(pString->nLength) + pString->nLength;
}

// 0x0000000140749520
int sub_0000000140749520(Message_140749520* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal = VarintSize(pThis->nFirst) + 1;
        if ((pThis->nHasBits >> 1) & 1)
            nTotal += StringSize(pThis->pFirstString) + 1;
        if ((pThis->nHasBits >> 2) & 1)
            nTotal += StringSize(pThis->pSecondString) + 1;
        if ((pThis->nHasBits >> 3) & 1)
            nTotal += VarintSize(pThis->nSecond) + 1;
        if ((pThis->nHasBits >> 4) & 1)
            nTotal += StringSize(pThis->pThirdString) + 1;
        if ((pThis->nHasBits >> 5) & 1)
            nTotal += sub_0000000140A6BCC0(pThis->pMessage) + 1;
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return nTotal;
}
