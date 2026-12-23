extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_0000000140F740B0
{
    virtual ~Counted_0000000140F740B0();
    long volatile nRefs;            // 0x08
};

extern const char g_00000001417B1880[];   // 0x00000001417B1880
extern const char g_00000001417560E8[];   // 0x00000001417560E8

struct Object_0000000140F740B0
{
    const void* volatile pVtbl;             // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x58 - 0x18];              // 0x18
    char tMember58[0x68 - 0x58];            // 0x58
    char tMember68[0x80 - 0x68];            // 0x68
    Counted_0000000140F740B0* pShared;      // 0x80
};

struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

// Destructor: drops the shared object at +0x80, tears down the members at +0x68 and +0x58, then the base part.
// 0x0000000140F740B0
void sub_0000000140F740B0(Object_0000000140F740B0* pThis)
{
    pThis->pVtbl = g_00000001417B1880;
    _ReadWriteBarrier();
    Counted_0000000140F740B0* pObject = pThis->pShared;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        pObject->~Counted_0000000140F740B0();
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject, 0);
        else
            sub_00000001407E3030(pObject, 0);
    }
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tMember68);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tMember58);
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->tBase18);
}
