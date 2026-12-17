// Computes a protobuf message's size (an optional uint32, string and uint64, then unknown fields), caches it,
// and returns it with its length prefix.
struct Node_1407255D0
{
    void* p0;
    void* p8;
};

struct Metadata_1407255D0
{
    Node_1407255D0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct String_1407255D0
{
    const char* pData;
    unsigned int nLength;
};

unsigned int sub_0000000140A6BCC0(unsigned long long nValue);   // 0x0000000140A6BCC0

struct Message_1407255D0
{
    void* pVtbl;                            // 0x00
    Metadata_1407255D0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    String_1407255D0* pName;                // 0x18
    unsigned long long nValue;              // 0x20
    unsigned int nId;                       // 0x28
};

static inline int VarintSize(unsigned int n)
{
    if (n < 0x80) return 1;
    if (n < 0x4000) return 2;
    if (n < 0x200000) return 3;
    if (n < 0x10000000) return 4;
    return 5;
}

// 0x00000001407255D0
int sub_00000001407255D0(Message_1407255D0* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal = VarintSize(pThis->nId) + 1;
        if ((pThis->nHasBits >> 1) & 1)
        {
            unsigned int nLength = pThis->pName->nLength;
            nTotal += 1 + VarintSize(nLength) + nLength;
        }
        if ((pThis->nHasBits >> 2) & 1)
            nTotal += sub_0000000140A6BCC0(pThis->nValue) + 1;
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return VarintSize(nTotal) + nTotal;
}
