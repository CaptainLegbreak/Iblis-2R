extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_0000000140FBDF80
{
    virtual ~Counted_0000000140FBDF80();
    long volatile nRefs;            // 0x08
};

extern const char g_00000001416CE9A0[];   // 0x00000001416CE9A0
extern const char g_00000001416CEA00[];   // 0x00000001416CEA00
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

struct Object_0000000140FBDF80
{
    const void* volatile pVtbl;             // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x50 - 0x18];              // 0x18
    const void* volatile pVtbl50;           // 0x50
    char unk0x58[0xD0 - 0x58];
    Counted_0000000140FBDF80* pShared;      // 0xD0
};

struct Owner_F79DD0;
void sub_0000000140EF5AA0(Owner_F79DD0* pMember);   // 0x0000000140EF5AA0
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

// Destructor: drops the shared object at +0xD0, tears down the member at +0x50, then the base part.
// 0x0000000140FBDF80
void sub_0000000140FBDF80(Object_0000000140FBDF80* pThis)
{
    pThis->pVtbl = g_00000001416CE9A0;
    pThis->pVtbl50 = g_00000001416CEA00;
    _ReadWriteBarrier();
    Counted_0000000140FBDF80* pObject = pThis->pShared;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        pObject->~Counted_0000000140FBDF80();
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject, 0);
        else
            sub_0000000140771F10(pObject, 0);
    }
    sub_0000000140EF5AA0((Owner_F79DD0*)&pThis->pVtbl50);
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->tBase18);
}
