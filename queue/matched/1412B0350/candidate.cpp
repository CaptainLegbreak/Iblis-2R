struct Unknown_14074CA20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct Item_1412B0350;

struct RepeatedPtr_1412B0350
{
    void** ppElements;                      // 0x00
    int nCurrentSize;                       // 0x08
    int nAllocatedSize;                     // 0x0C
    int nTotalSize;                         // 0x10

    int size() const { return nCurrentSize; }
    Item_1412B0350* Get(int nIndex) const { return static_cast<Item_1412B0350*>(ppElements[nIndex]); }
};

struct Message_1412B0350
{
    void* pVtbl;                            // 0x00
    Unknown_14074CA20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue;              // 0x18
    RepeatedPtr_1412B0350 tItems;           // 0x20
};

unsigned VarintSize64(unsigned long long nValue);   // 0x0000000140A6BCC0
int sub_000000014122B250(Item_1412B0350* pItem);   // 0x000000014122B250
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

// Computes the serialized size (the optional string, then each repeated sub-message, then unknown fields) and caches it at +0x14.
// 0x00000001412B0350
int sub_00000001412B0350(Message_1412B0350* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    bool bAny = (nBits & 0xFF) != 0;
    if (bAny & static_cast<unsigned char>(nBits))
        nSize = VarintSize64(pThis->nValue) + 1;
    nSize += 1 * pThis->tItems.size();
    for (int i = 0; i < pThis->tItems.size(); ++i)
        nSize += sub_000000014122B250(pThis->tItems.Get(i));
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += Size(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
