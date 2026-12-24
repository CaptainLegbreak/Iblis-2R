extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_0000000140EEFD80
{
    virtual ~Counted_0000000140EEFD80();
    long volatile nRefs;            // 0x08
};

extern const char g_00000001416C4250[];   // 0x00000001416C4250
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

struct Object_0000000140EEFD80
{
    const void* volatile pVtbl;             // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x58 - 0x18];              // 0x18
    char tMember58[0x68 - 0x58];            // 0x58
    char tMember68[0x80 - 0x68];            // 0x68
    Counted_0000000140EEFD80* pShared;      // 0x80
};

struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

// Destructor: drops the shared object at +0x80, tears down the members at +0x68 and +0x58, then the base part.
// 0x0000000140EEFD80
void sub_0000000140EEFD80(Object_0000000140EEFD80* pThis)
{
    pThis->pVtbl = g_00000001416C4250;
    _ReadWriteBarrier();
    Counted_0000000140EEFD80* pObject = pThis->pShared;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        pObject->~Counted_0000000140EEFD80();
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject, 0);
        else
            sub_0000000140771F10(pObject, 0);
    }
    sub_0000000140778900((RefArray_140778900*)pThis->tMember68);
    sub_0000000140778900((RefArray_140778900*)pThis->tMember58);
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->tBase18);
}
