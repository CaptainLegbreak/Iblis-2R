extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

// A reference-counted object that releases itself through its second slot on the last reference.
struct SelfReleasing_140EE18C0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;
};

extern const char g_00000001416C37D0[];   // 0x00000001416C37D0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

struct Object_140EE18C0
{
    const void* pVtbl;                      // 0x00
    char aPad08[0x10];
    char aMember18[0x38];                   // 0x18
    Shared_00000001405A5060* pShared;       // 0x50
    char aPad58[0x8];
    SelfReleasing_140EE18C0* pSelfReleasing;   // 0x60
};

// Destructor: drops the two shared references (the second destroyed and freed on its last reference), then runs the
// base class's destructor on its member.
// 0x0000000140EE18C0
void sub_0000000140EE18C0(Object_140EE18C0* pThis)
{
    pThis->pVtbl = g_00000001416C37D0;
    SelfReleasing_140EE18C0* pSelfReleasing = pThis->pSelfReleasing;
    if (pSelfReleasing && _InterlockedExchangeAdd(&pSelfReleasing->nRefs, -1) == 1)
        pSelfReleasing->Release();
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->aMember18);
}
