// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" __int64 _InterlockedExchangeAdd64(__int64 volatile* pAddend, __int64 nValue);
#pragma intrinsic(_InterlockedExchangeAdd64)
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

extern volatile __int64 g_0000000141E538A0;   // 0x0000000141E538A0
extern const char* g_0000000141D1C710[];   // 0x0000000141D1C710
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Queue_140B64180;
struct Owner_140B64180
{
    char pad000[0xA28];
    Queue_140B64180* pQueue;                // 0xA28
};
struct Completion_140B64180
{
    char pad00[0x20];
    void (*pfnDone)(void* pContext, Owner_140B64180* pOwner, void* pArg);   // 0x20
    void* volatile pContext;                // 0x28
    void* hEvent;                           // 0x30
    int nError;                             // 0x38
};
struct Write_140B64180
{
    Owner_140B64180* pOwner;                // 0x00
    char pad08[0x28];
    const void* pData;                      // 0x30
    unsigned int nSize;                     // 0x38
    char pad3C[0x14];
    void* pArg;                             // 0x50
    Completion_140B64180* volatile pCompletion;   // 0x58
    void* pFile;                            // 0x60
};

void sub_0000000140B64270(void* pContext);   // 0x0000000140B64270
struct Id_140B64180 { unsigned long long n; Id_140B64180(unsigned long long x) : n(x) {} };
unsigned int sub_0000000140B64BB0(Queue_140B64180* pQueue, void* pFile, const void* pData, unsigned int nSize, Id_140B64180 tId, void (*pfnDone)(void*), void* pContext);   // 0x0000000140B64BB0

// Queues the write of a reallocated key; when it cannot be queued, reports the error and finishes the request at once.
// 0x0000000140B64180
void sub_0000000140B64180(Write_140B64180* pWrite)
{
    const unsigned long long nNext = _InterlockedExchangeAdd64(&g_0000000141E538A0, 1) + 1;
    Owner_140B64180* pOwner = pWrite->pOwner;
    const Id_140B64180 tId((nNext & 0x00FFFFFFFFFFFFFFull) | 0x0100000000000000ull);
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (pOwner->pQueue) pNone = 0; else pNone = (void*)(pOwner->pQueue); if (pNone) { _ReadWriteBarrier(); } }

    const unsigned int nError = sub_0000000140B64BB0(pOwner->pQueue, pWrite->pFile, pWrite->pData, pWrite->nSize, tId, sub_0000000140B64270, pWrite);
    if (nError)
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to queue async write during key reallocation. Error: %s", g_0000000141D1C710[nError]);
        pWrite->pCompletion->nError = nError;
        void (*pfnDone)(void*, Owner_140B64180*, void*) = pWrite->pCompletion->pfnDone;
        void* pContext = pWrite->pCompletion->pContext;
        SetEvent(pWrite->pCompletion->hEvent);
        if (pfnDone)
            pfnDone(pContext, pWrite->pOwner, pWrite->pArg);
    }
}
