extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct _RTL_CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pMember);   // 0x00000001407E9A20

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_0000000140FA2F70;
void sub_0000000140FA2F70(Object_0000000140FA2F70* pThis);   // 0x0000000140FA2F70

extern void* const g_00000001417B9130[];   // 0x00000001417B9130

inline void FreeMemory_140FBC3F0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_140FBC3F0
{
    void** volatile pVtbl;                      // 0x000
    char pad008[0x148 - 0x008];
    void* pBuffer148;                           // 0x148
    char pad150[0x158 - 0x150];
    char aMember158[0x10];                      // 0x158
    char aMember168[0x10];                      // 0x168
    Shared_0000000140614050* pShared;           // 0x178
    _RTL_CRITICAL_SECTION tLock;                // 0x180
    char pad1A8[0x1B8 - 0x1A8];
    void* pBuffer1B8;                           // 0x1B8
};

// Destructor: frees the buffer at 0x1B8, deletes the lock, drops the shared member, destroys the two members at
// 0x168 and 0x158, frees the buffer at 0x148 and runs the base destructor.
// 0x0000000140FBC3F0
void sub_0000000140FBC3F0(Object_140FBC3F0* pThis)
{
    pThis->pVtbl = (void**)g_00000001417B9130;
    void* pBuffer = pThis->pBuffer1B8;
    if (pBuffer)
    {
        FreeMemory_140FBC3F0(pBuffer);
        pThis->pBuffer1B8 = 0;
    }
    DeleteCriticalSection(&pThis->tLock);
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        FreeMemory_140FBC3F0(pShared);
    }
    sub_00000001407E9A20(reinterpret_cast<RefArray_1407E9A20*>(pThis->aMember168));
    sub_00000001407E9A20(reinterpret_cast<RefArray_1407E9A20*>(pThis->aMember158));
    if (pThis->pBuffer148)
    {
        FreeMemory_140FBC3F0(pThis->pBuffer148);
        pThis->pBuffer148 = 0;
    }
    sub_0000000140FA2F70((Object_0000000140FA2F70*)pThis);
}
