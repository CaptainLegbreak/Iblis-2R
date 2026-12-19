// Computes the serialized size of a message with two varints, a string, a sub-message and a fixed32, caching it.
struct Node_1407569E0
{
    void* p0;
    void* p8;
};

struct Metadata_1407569E0
{
    Node_1407569E0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct String_1407569E0
{
    const char* pData;
    unsigned int nLength;
};

int sub_0000000140A6BCC0(void* pMessage);   // 0x0000000140A6BCC0

struct Message_1407569E0
{
    void* pVtbl;                            // 0x00
    Metadata_1407569E0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nFirst;                    // 0x18
    unsigned int nSecond;                   // 0x1C
    String_1407569E0* pName;                // 0x20
    void* pMessage;                         // 0x28
    float fValue;                           // 0x30
};

inline int VarintSize_1407569E0(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    if (nValue < 0x10000000)
        return 4;
    return 5;
}

// 0x00000001407569E0
int sub_00000001407569E0(Message_1407569E0* pThis)
{
    int nTotal = 0;
    unsigned int nHasBits = pThis->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
            nTotal = VarintSize_1407569E0(pThis->nFirst) + 1;
        if ((nHasBits >> 1) & 1)
            nTotal += VarintSize_1407569E0(pThis->nSecond) + 1;
        if ((nHasBits >> 2) & 1)
        {
            unsigned int nLength = pThis->pName->nLength;
            nTotal += VarintSize_1407569E0(nLength) + nLength + 1;
        }
        if ((nHasBits >> 3) & 1)
            nTotal += sub_0000000140A6BCC0(pThis->pMessage) + 1;
        if ((nHasBits >> 4) & 1)
            nTotal += 5;
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return nTotal;
}
