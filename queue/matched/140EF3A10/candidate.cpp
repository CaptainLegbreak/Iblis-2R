extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
extern const char g_00000001416C4550[];   // 0x00000001416C4550

inline void Free_140EF3A10(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_140EF3A10
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                // 0x08
};

struct Object_140EF3A10
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];
    char tMember[0x38];                 // 0x18
    Shared_140EF3A10* pShared;          // 0x50
    void* pBuffer;                      // 0x58
};

// Destructor: frees the buffer, drops the reference on the shared object (destroying and freeing it on the last one),
// then runs the base destructor, which destroys the member at +0x18.
// 0x0000000140EF3A10
void sub_0000000140EF3A10(Object_140EF3A10* pObject, int nUnused)
{
    pObject->pVtbl = g_00000001416C4550;
    if (pObject->pBuffer)
    {
        Free_140EF3A10(pObject->pBuffer);
        pObject->pBuffer = nullptr;
    }
    Shared_140EF3A10* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_140EF3A10(pShared);
    }
    pObject->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pObject->tMember);
}
