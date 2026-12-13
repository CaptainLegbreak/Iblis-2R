// Enters a lazily set up critical section (the shared one when none is given), setting it up once on first use.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchange)

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct LazyLock_0000000140AE28B0
{
    volatile long nState;   // 0x00: 2 once set up
    int nPad;
    CRITICAL_SECTION tSection;   // 0x08
};

extern LazyLock_0000000140AE28B0 g_0000000141F25E78;   // 0x0000000141F25E78

bool sub_0000000140AE2830(LazyLock_0000000140AE28B0* pLock);   // 0x0000000140AE2830
void sub_0000000140AE28A0(CRITICAL_SECTION* pSection);   // 0x0000000140AE28A0

// 0x0000000140AE28B0
void sub_0000000140AE28B0(void* pLock)
{
    LazyLock_0000000140AE28B0* pThis = pLock ? (LazyLock_0000000140AE28B0*)pLock : &g_0000000141F25E78;
    CRITICAL_SECTION* pSection = &pThis->tSection;
    if (_InterlockedCompareExchange(&pThis->nState, 0, 0) != 2 && sub_0000000140AE2830(pThis))
    {
        sub_0000000140AE28A0(pSection);
        _InterlockedExchange(&pThis->nState, 2);
    }
    EnterCriticalSection(pSection);
}
