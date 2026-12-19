struct Node_141215AC0
{
    void* p0;
    void* p8;
};

struct Metadata_141215AC0
{
    Node_141215AC0* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_141215AC0
{
    void* pVtbl;                            // 0x00
    Metadata_141215AC0 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    void* pField;                           // 0x18
};

extern Message_141215AC0* g_0000000141E0FE80;   // 0x0000000141E0FE80

int sub_00000001411821E0(void* pMessage);   // 0x00000001411821E0

inline int VarintSize32_141215AC0(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    return nValue < 0x10000000 ? 4 : 5;
}

// Computes the serialized size of the message with one optional sub-message, caching it.
// 0x0000000141215AC0
int sub_0000000141215AC0(Message_141215AC0* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
        {
            void* pMessage = pThis->pField ? pThis->pField : g_0000000141E0FE80->pField;
            int nSize = sub_00000001411821E0(pMessage);
            nTotal = nSize + 1 + VarintSize32_141215AC0(nSize);
        }
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return nTotal;
}
