struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Item_1412B8610;
int sub_00000001411DC280(Item_1412B8610* pItem);   // 0x00000001411DC280

struct RepeatedPtr_141261A60
{
    void** ppElements;                      // 0x00
    int nCurrentSize;                       // 0x08
    int nAllocatedSize;                     // 0x0C
    int nTotalSize;                         // 0x10

    int size() const { return nCurrentSize; }
    Item_1412B8610* Get(int nIndex) const { return static_cast<Item_1412B8610*>(ppElements[nIndex]); }
};

struct Message_141261A60
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    RepeatedPtr_141261A60 tItems;           // 0x18
};

inline int VarintSize32_141261A60(unsigned int nValue)
{
    if (nValue < (1 << 7))
        return 1;
    if (nValue < (1 << 14))
        return 2;
    if (nValue < (1 << 21))
        return 3;
    if (nValue < (1 << 28))
        return 4;
    return 5;
}

// Computes the serialized size (each repeated sub-message, then unknown fields), caches it at +0x14 and returns
// it with its own length prefix.
// 0x0000000141261A60
int sub_0000000141261A60(Message_141261A60* pThis)
{
    int nSize = 1 * pThis->tItems.size();
    for (int i = 0; i < pThis->tItems.size(); ++i)
        nSize += sub_00000001411DC280(pThis->tItems.Get(i));
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += Size(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return VarintSize32_141261A60(nSize) + nSize;
}
