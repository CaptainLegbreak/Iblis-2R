extern "C" long _InterlockedCompareExchange(volatile long*,long,long);
extern "C" void _mm_pause();
extern "C" void _mm_mfence();
extern "C" unsigned long long __rdtsc();
#pragma intrinsic(_InterlockedCompareExchange,_mm_pause,_mm_mfence,__rdtsc)
extern "C" __declspec(dllimport) int SwitchToThread();
extern "C" __declspec(dllimport) void Sleep(unsigned long);
extern unsigned int g_0000000141DEA100; // 0x0000000141DEA100
struct SharedLock_14093E9A0 { volatile long nValue; };
struct Guard_14093E9A0 { SharedLock_14093E9A0* pLock; };
inline bool TryAcquire(SharedLock_14093E9A0* pLock) {
    return _InterlockedCompareExchange(&pLock->nValue,(long)0x80000000u,0)==0;
}
// non-original: names the cycle-delay operation separately to preserve its operand lifetime.
inline void DelayCycles(unsigned int nDelay) {
        unsigned long long nStart=__rdtsc();
delay_test:
        struct W_nDelta_1 { long long v; }; W_nDelta_1 w_nDelta; w_nDelta.v = (long long)(__rdtsc()-g_0000000141DEA100-nStart); long long& nDelta = w_nDelta.v;
        const long long nElapsed=(nDelta>=1) ? nDelta : 1;
        if((unsigned long long)nElapsed>=nDelay) return;
        _mm_pause();
        goto delay_test;
}
// non-original: explicit delay-loop label preserves the observed unpeeled loop.
__forceinline void Backoff(unsigned int& nCounter) {
    struct W_nCount_2 { unsigned int v; }; W_nCount_2 w_nCount; w_nCount.v = nCounter++; unsigned int& nCount = w_nCount.v;
    if(nCount<8) _mm_pause();
    else if(nCount<16) {
        DelayCycles(nCount*80);
    } else if(nCount<48) SwitchToThread();
    else Sleep(0);
}
// Exclusive lock guard: atomically sets the high bit when idle, with staged backoff.
// 0x000000014093E9A0
Guard_14093E9A0* sub_000000014093E9A0(Guard_14093E9A0* pThis,SharedLock_14093E9A0* pLock) {
    pThis->pLock=pLock;
    if(!TryAcquire(pLock)) {
        unsigned int nCount=0;
        while(!TryAcquire(pLock)) Backoff(nCount);
        _mm_mfence();
        return pThis;
    }
    _mm_mfence();
    return pThis;
}
