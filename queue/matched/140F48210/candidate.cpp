typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130
// 0x0000000140F0A650
void sub_0000000140F0A650(void* pMember);

extern char g_000000014171B3F0[];   // 0x000000014171B3F0
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern void* g_00000001417B0070[];   // 0x00000001417B0070
extern void* g_00000001417B0068[];   // 0x00000001417B0068

struct Releasable_140F48210
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

inline void FreeMemory_140F48210(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_140F48210
{
    void** volatile pVtbl;                  // 0x00
    char pad08[0x10];
    void** volatile pSecondVtbl;            // 0x18
    char pad20[0x10];
    char tMember[8];                        // 0x30
    char pad38[0x60 - 0x38];
    Releasable_140F48210* pRef;             // 0x60
    char pad68[0x98 - 0x68];
    void* volatile pItems;                  // 0x98
    int nItemSize;                          // 0xA0 (item count)
    char padA4[4];
    void* volatile pBuffer;                 // 0xA8
};

// Destructor: frees the buffer at 0xA8, clears and frees the block at 0x98, drops the reference at 0x60, then runs
// the two base destructors (0x140EDE2F0's body, then the root vtables).
// 0x0000000140F48210
void sub_0000000140F48210(Object_140F48210* pThis)
{
    pThis->pVtbl = g_00000001417B0070;
    pThis->pSecondVtbl = g_00000001417B0068;
    void* pBuffer = pThis->pBuffer;
    if (pBuffer)
    {
        FreeMemory_140F48210(pBuffer);
        pThis->pBuffer = 0;
    }
    void* pItems = pThis->pItems;
    if (pItems)
    {
        sub_00000001407E6130((Counted_1407E6130**)pItems, 0, pThis->nItemSize);
        pItems = pThis->pItems;
        if (pItems)
        {
            FreeMemory_140F48210(pItems);
            pThis->pItems = 0;
        }
    }
    Releasable_140F48210* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = vt_DerivedSecond_140FBD990;
    sub_0000000140F0A650(&pThis->tMember);
    pThis->pSecondVtbl = reinterpret_cast<void**>((char*)g_00000001417320E0);
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014171B3F0);
}
