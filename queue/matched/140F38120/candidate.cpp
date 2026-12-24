extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pMember);   // 0x0000000140778900

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_0000000140F1EC40;
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis);   // 0x0000000140F1EC40

extern void* const g_00000001416CBB88[];   // 0x00000001416CBB88

inline void FreeMemory_140F38120(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_140F38120
{
    void** volatile pVtbl;                      // 0x000
    char pad008[0x148 - 0x008];
    void* pBuffer148;                           // 0x148
    char pad150[0x158 - 0x150];
    char aMember158[0x10];                      // 0x158
    char aMember168[0x10];                      // 0x168
    Shared_00000001405A5060* pShared;           // 0x178
    _RTL_CRITICAL_SECTION tLock;                // 0x180
    char pad1A8[0x1B8 - 0x1A8];
    void* pBuffer1B8;                           // 0x1B8
};

// Destructor: frees the buffer at 0x1B8, deletes the lock, drops the shared member, destroys the two members at
// 0x168 and 0x158, frees the buffer at 0x148 and runs the base destructor.
// 0x0000000140F38120
void sub_0000000140F38120(Object_140F38120* pThis)
{
    pThis->pVtbl = (void**)g_00000001416CBB88;
    void* pBuffer = pThis->pBuffer1B8;
    if (pBuffer)
    {
        FreeMemory_140F38120(pBuffer);
        pThis->pBuffer1B8 = 0;
    }
    DeleteCriticalSection(&pThis->tLock);
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        FreeMemory_140F38120(pShared);
    }
    sub_0000000140778900(reinterpret_cast<RefArray_140778900*>(pThis->aMember168));
    sub_0000000140778900(reinterpret_cast<RefArray_140778900*>(pThis->aMember158));
    if (pThis->pBuffer148)
    {
        FreeMemory_140F38120(pThis->pBuffer148);
        pThis->pBuffer148 = 0;
    }
    sub_0000000140F1EC40((Object_0000000140F1EC40*)pThis);
}
