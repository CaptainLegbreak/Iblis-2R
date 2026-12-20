extern void const* g_0000000141658BC0;   // 0x0000000141658BC0

struct SmallVec4_140538630
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10, top bit: pData is the inline storage
    char aInline[0xA0];                 // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x8000000000000004;
    }
};

struct SmallVec10_140538630
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10, top bit: pData is the inline storage
    char aInline[0x50];                 // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000A;
    }
};

void sub_000000014053A380(SmallVec4_140538630* pThis, SmallVec4_140538630* pOther);   // 0x000000014053A380
void sub_0000000140539C80(SmallVec10_140538630* pThis, SmallVec10_140538630* pOther);   // 0x0000000140539C80

struct Payload_140538630
{
    int nValue;                         // 0x00
    int nPad;
    SmallVec4_140538630 tList;          // 0x08
};

struct Object_140538630
{
    void* p00;                          // 0x00
    void const* pFirst;                 // 0x08
    void const* pSecond;                // 0x10
    void* p18;                          // 0x18
    struct { float x, y, z, w; } tValues; // 0x20
    int n30;                            // 0x30
    bool b34;                           // 0x34
    Payload_140538630 tPayload;         // 0x38
    bool bHasPayload;                   // 0xF8
    SmallVec10_140538630 tItems;        // 0x100
};

// Move constructor: takes the fields, leaves the two moved pointers at the shared empty value, and moves the optional
// payload and the item list.
// 0x0000000140538630
Object_140538630* sub_0000000140538630(Object_140538630* pThis, Object_140538630* pOther)
{
    pThis->p00 = pOther->p00;
    pThis->pFirst = pOther->pFirst;
    void const* pEmpty = g_0000000141658BC0;
    pOther->pFirst = pEmpty;
    void const* pSecond = pOther->pSecond;
    pOther->pSecond = pEmpty;
    pThis->pSecond = pSecond;
    pThis->p18 = pOther->p18;
    pThis->tValues = pOther->tValues;
    pThis->n30 = pOther->n30;
    pThis->b34 = pOther->b34;
    pThis->bHasPayload = pOther->bHasPayload;
    if (pThis->bHasPayload)
    {
        Payload_140538630* pDst = &pThis->tPayload;
        Payload_140538630* pSrc = &pOther->tPayload;
        pDst->nValue = pSrc->nValue;
        pDst->tList.Init();
        sub_000000014053A380(&pDst->tList, &pSrc->tList);
    }
    pThis->tItems.Init();
    sub_0000000140539C80(&pThis->tItems, &pOther->tItems);
    return pThis;
}
