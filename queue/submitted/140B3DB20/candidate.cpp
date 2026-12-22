// 0x0000000140B3DB20  takes a shared hold on an object's reader/writer word and returns a guard that keeps a counted
// reference to the object. The word is 0 when free, minus the reader count while shared, and the writer's thread id
// plus one while exclusive; the writing thread itself gets a guard with no hold. Waits spin with pause and yield
// with Sleep(0) every 1000 tries, then every 100000.

#include <intrin.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct Object_140B3DB20
{
    char aUnk00[0x08];
    volatile long nRefs;                // 0x08
    char aUnk0C[0x2C];
    volatile long long nLock;           // 0x38
};

struct Guard_140B3DB20
{
    Object_140B3DB20* pObject;          // 0x00
    volatile long long* pLock;          // 0x08
};

// 0x0000000140B3DB20
Guard_140B3DB20* sub_0000000140B3DB20(Object_140B3DB20* pThis, Guard_140B3DB20* pGuard)
{
    volatile long long* pLock = &pThis->nLock;
    long long nState = _InterlockedCompareExchange64(pLock, -1, 0);
    if (nState != 0)
    {
        if (nState > 0)
        {
            if (nState == (unsigned long long)GetCurrentThreadId() + 1)
            {
                pLock = nullptr;
                goto Done;
            }
            goto Spin;
        }
        for (;;)
        {
            do
            {
                long long nSeen = _InterlockedCompareExchange64(pLock, nState - 1, nState);
                if (nSeen == nState)
                    goto Done;
                nState = nSeen;
            } while (nState <= 0);
        Spin:
            struct W_nTries_2 { int v; }; W_nTries_2 w_nTries; w_nTries.v = 1000;
            for (;;)
            {
                if (--w_nTries.v <= 0)
                {
                    Sleep(0);
                    w_nTries.v += 100000;
                }
                _mm_pause();
                nState = _InterlockedCompareExchange64(pLock, -1, 0);
                if (nState == 0)
                    goto Done;
                if (nState <= 0)
                    break;
            }
        }
    }
Done:
    pGuard->pLock = pLock;
    pGuard->pObject = pThis;
    if (pThis)
        _InterlockedExchangeAdd(&pThis->nRefs, 1);
    return pGuard;
}
