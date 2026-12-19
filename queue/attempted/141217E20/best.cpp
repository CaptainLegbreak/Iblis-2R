struct Node_141217E20
{
    void* p0;
    void* p8;
};

struct Metadata_141217E20
{
    Node_141217E20* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message_141217E20
{
    void* pVtbl;                            // 0x00
    Metadata_141217E20 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    void* pField;                           // 0x18
};

extern Message_141217E20* g_0000000141E0FF30;   // 0x0000000141E0FF30

int sub_000000014118CA30(void* pMessage);   // 0x000000014118CA30

inline int VarintSize32_141217E20(unsigned int nValue)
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
// 0x0000000141217E20
int sub_0000000141217E20(Message_141217E20* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
        {
            void* pMessage = pThis->pField ? pThis->pField : g_0000000141E0FF30->pField;
            int nSize = sub_000000014118CA30(pMessage);
            nTotal = nSize + 1 + VarintSize32_141217E20(nSize);
        }
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return nTotal;
}
