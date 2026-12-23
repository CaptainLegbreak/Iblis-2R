extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_0000000141042250
{
    virtual ~Counted_0000000141042250();
    long volatile nRefs;            // 0x08
};

extern const char g_00000001417BC010[];   // 0x00000001417BC010
extern const char g_00000001417BBF80[];   // 0x00000001417BBF80
extern const char g_00000001417560E8[];   // 0x00000001417560E8

struct Object_0000000141042250
{
    const void* volatile pVtbl;             // 0x00
    char unk0x08[0x18 - 0x08];
    char tBase18[0x50 - 0x18];              // 0x18
    const void* volatile pVtbl50;           // 0x50
    char unk0x58[0xD0 - 0x58];
    Counted_0000000141042250* pShared;      // 0xD0
};

struct Owner_F79DD0;
void sub_0000000140F79DD0(Owner_F79DD0* pMember);   // 0x0000000140F79DD0
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

// Destructor: drops the shared object at +0xD0, tears down the member at +0x50, then the base part.
// 0x0000000141042250
void sub_0000000141042250(Object_0000000141042250* pThis)
{
    pThis->pVtbl = g_00000001417BC010;
    pThis->pVtbl50 = g_00000001417BBF80;
    _ReadWriteBarrier();
    Counted_0000000141042250* pObject = pThis->pShared;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        pObject->~Counted_0000000141042250();
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject, 0);
        else
            sub_00000001407E3030(pObject, 0);
    }
    sub_0000000140F79DD0((Owner_F79DD0*)&pThis->pVtbl50);
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->tBase18);
}
