struct Unknown_1406DCD20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct Message_1411C4430;

struct RepeatedPtr_1411C27A0
{
    void** ppElements;                      // 0x00
    int nCurrentSize;                       // 0x08
    int nAllocatedSize;                     // 0x0C
    int nTotalSize;                         // 0x10

    int size() const { return nCurrentSize; }
    Message_1411C4430* Get(int nIndex) const { return static_cast<Message_1411C4430*>(ppElements[nIndex]); }
};

struct Message_1411C27A0
{
    void* pVtbl;                            // 0x00
    Unknown_1406DCD20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue;              // 0x18
    RepeatedPtr_1411C27A0 tItems;           // 0x20
};

unsigned VarintSize64(unsigned long long nValue);   // 0x00000001409F1FB0
int sub_00000001411C4430(const Message_1411C4430& value);   // 0x00000001411C4430
int Size(Unknown_1406DCD20** ppUnknown);   // 0x00000001409F32A0

// Computes the serialized size (the optional string, then each repeated sub-message, then unknown fields) and caches it at +0x14.
// 0x00000001411C27A0
int sub_00000001411C27A0(Message_1411C27A0* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    bool bAny = (nBits & 0xFF) != 0;
    if (bAny & static_cast<unsigned char>(nBits))
        nSize = VarintSize64(pThis->nValue) + 1;
    nSize += 1 * pThis->tItems.size();
    for (int i = 0; i < pThis->tItems.size(); ++i)
        nSize += sub_00000001411C4430(*(const Message_1411C4430*)(pThis->tItems.Get(i)));
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += Size(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
