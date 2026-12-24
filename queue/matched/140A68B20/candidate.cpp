// Enters a lazily set up critical section (the shared one when none is given), setting it up once on first use.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchange)

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct LazyLock_0000000140A68B20
{
    volatile long nState;   // 0x00: 2 once set up
    int nPad;
    CRITICAL_SECTION tSection;   // 0x08
};

extern LazyLock_0000000140A68B20 g_0000000141E36C08;   // 0x0000000141E36C08

bool sub_0000000140A68AA0(long volatile* pLock);   // 0x0000000140A68AA0
void sub_0000000140A68B10(CRITICAL_SECTION* pSection);   // 0x0000000140A68B10

// 0x0000000140A68B20
void sub_0000000140A68B20(void* pLock)
{
    LazyLock_0000000140A68B20* pThis = pLock ? (LazyLock_0000000140A68B20*)pLock : &g_0000000141E36C08;
    CRITICAL_SECTION* pSection = &pThis->tSection;
    if (_InterlockedCompareExchange(&pThis->nState, 0, 0) != 2 && sub_0000000140A68AA0((long*)pThis))
    {
        sub_0000000140A68B10(pSection);
        _InterlockedExchange(&pThis->nState, 2);
    }
    EnterCriticalSection(pSection);
}
