typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
// 0x0000000140E86320
void sub_0000000140E86320(void* pMember);

extern char g_000000014162FB10[];   // 0x000000014162FB10
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern void* g_00000001416C2A90[];   // 0x00000001416C2A90
extern void* g_00000001416C2A68[];   // 0x00000001416C2A68

struct Releasable_140EC3EE0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

inline void FreeMemory_140EC3EE0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_140EC3EE0
{
    void** volatile pVtbl;                  // 0x00
    char pad08[0x10];
    void** volatile pSecondVtbl;            // 0x18
    char pad20[0x10];
    char tMember[8];                        // 0x30
    char pad38[0x60 - 0x38];
    Releasable_140EC3EE0* pRef;             // 0x60
    char pad68[0x98 - 0x68];
    void* volatile pItems;                  // 0x98
    int nItemSize;                          // 0xA0 (item count)
    char padA4[4];
    void* volatile pBuffer;                 // 0xA8
};

// Destructor: frees the buffer at 0xA8, clears and frees the block at 0x98, drops the reference at 0x60, then runs
// the two base destructors (0x140E5A020's body, then the root vtables).
// 0x0000000140EC3EE0
void sub_0000000140EC3EE0(Object_140EC3EE0* pThis)
{
    pThis->pVtbl = g_00000001416C2A90;
    pThis->pSecondVtbl = g_00000001416C2A68;
    void* pBuffer = pThis->pBuffer;
    if (pBuffer)
    {
        FreeMemory_140EC3EE0(pBuffer);
        pThis->pBuffer = 0;
    }
    void* pItems = pThis->pItems;
    if (pItems)
    {
        sub_0000000140775010((Counted_140775010**)pItems, 0, pThis->nItemSize);
        pItems = pThis->pItems;
        if (pItems)
        {
            FreeMemory_140EC3EE0(pItems);
            pThis->pItems = 0;
        }
    }
    Releasable_140EC3EE0* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    pThis->pVtbl = g_00000001416C26B8;
    pThis->pSecondVtbl = vt_DerivedSecond_140F396C0;
    sub_0000000140E86320(&pThis->tMember);
    pThis->pSecondVtbl = reinterpret_cast<void**>((char*)g_0000000141645A60);
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014162FB10);
}
