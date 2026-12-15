extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

// A reference-counted object that releases itself through its second slot on the last reference.
struct SelfReleasing_140F65BF0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;
};

extern const char g_00000001417B0DD0[];   // 0x00000001417B0DD0
extern const char g_00000001417560E8[];   // 0x00000001417560E8
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

struct Object_140F65BF0
{
    const void* pVtbl;                      // 0x00
    char aPad08[0x10];
    char aMember18[0x38];                   // 0x18
    Shared_0000000140614050* pShared;       // 0x50
    char aPad58[0x8];
    SelfReleasing_140F65BF0* pSelfReleasing;   // 0x60
};

// Destructor: drops the two shared references (the second destroyed and freed on its last reference), then runs the
// base class's destructor on its member.
// 0x0000000140F65BF0
void sub_0000000140F65BF0(Object_140F65BF0* pThis)
{
    pThis->pVtbl = g_00000001417B0DD0;
    SelfReleasing_140F65BF0* pSelfReleasing = pThis->pSelfReleasing;
    if (pSelfReleasing && _InterlockedExchangeAdd(&pSelfReleasing->nRefs, -1) == 1)
        pSelfReleasing->Release();
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->aMember18);
}
