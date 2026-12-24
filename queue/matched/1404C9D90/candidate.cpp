extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const void* const g_0000000141576E20;   // 0x0000000141576E20

struct SmallVec4_1404C9D90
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

struct Array_1404CB3E0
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

void sub_00000001404CBAE0(SmallVec4_1404C9D90* pThis, SmallVec4_1404C9D90* pOther);   // 0x00000001404CBAE0
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001404CB3E0(Array_1404CB3E0* pThis, Array_1404CB3E0* pFrom);   // 0x00000001404CB3E0

struct Payload_1404C9D90
{
    int nValue;                         // 0x00
    int nPad;
    SmallVec4_1404C9D90 tList;          // 0x08
};

struct Object_1404C9D90
{
    void* p00;                          // 0x00
    void const* pFirst;                 // 0x08
    void const* pSecond;                // 0x10
    void* p18;                          // 0x18
    struct { float x, y, z, w; } tValues; // 0x20
    int n30;                            // 0x30
    bool b34;                           // 0x34
    Payload_1404C9D90 tPayload;         // 0x38
    bool bHasPayload;                   // 0xF8
    Array_1404CB3E0 tItems;        // 0x100
};

// Move constructor: takes the fields, leaves the two moved pointers at the shared empty value, and moves the optional
// payload and the item list.
// 0x00000001404C9D90
Object_1404C9D90* sub_00000001404C9D90(Object_1404C9D90* pThis, Object_1404C9D90* pOther)
{
    pThis->p00 = pOther->p00;
    pThis->pFirst = pOther->pFirst;
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_pEmpty { void const* value; };
    Holder_pEmpty t_pEmpty;
    t_pEmpty.value = (*(void const**)&g_0000000141576E20);
    pOther->pFirst = t_pEmpty.value;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    void const* pSecond = pOther->pSecond;
    pThis->pSecond = pSecond;
    pOther->pSecond = t_pEmpty.value;
    pThis->p18 = pOther->p18;
    pThis->tValues = pOther->tValues;
    pThis->n30 = pOther->n30;
    pThis->b34 = pOther->b34;
    pThis->bHasPayload = pOther->bHasPayload;
    if (pThis->bHasPayload)
    {
        Payload_1404C9D90* pDst = &pThis->tPayload;
        Payload_1404C9D90* pSrc = &pOther->tPayload;
        pDst->nValue = pSrc->nValue;
        pDst->tList.Init();
        sub_00000001404CBAE0(&pDst->tList, &pSrc->tList);
    }
    pThis->tItems.Init();
    sub_00000001404CB3E0(&pThis->tItems, &pOther->tItems);
    return pThis;
}
