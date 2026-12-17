extern "C" long _InterlockedCompareExchange(volatile long*,long,long);
extern "C" void _mm_pause();
extern "C" void _mm_mfence();
extern "C" unsigned long long __rdtsc();
#pragma intrinsic(_InterlockedCompareExchange,_mm_pause,_mm_mfence,__rdtsc)
extern "C" __declspec(dllimport) int SwitchToThread();
extern "C" __declspec(dllimport) void Sleep(unsigned long);
extern unsigned int g_0000000141DEA100; // 0x0000000141DEA100
struct SharedLock_1407F3760 { volatile long nValue; };
struct Guard_1407F3760 { SharedLock_1407F3760* pLock; };
inline bool TryAcquire(SharedLock_1407F3760* pLock) {
    long nValue=pLock->nValue&0x7FFFFFFF;
    return _InterlockedCompareExchange(&pLock->nValue,nValue+1,nValue)==nValue;
}
// non-original: names the cycle-delay operation separately to preserve its operand lifetime.
__forceinline void DelayCycles(unsigned int nDelay) {
        unsigned long long nStart=__rdtsc();
delay_test:
        const long long nDelta=(long long)(__rdtsc()-g_0000000141DEA100-nStart);
        const long long nElapsed=(nDelta>=1) ? nDelta : 1;
        if((unsigned long long)nElapsed>=nDelay) return;
        _mm_pause();
        goto delay_test;
}
// non-original: explicit delay-loop label preserves the observed unpeeled loop.
__forceinline void Backoff(unsigned int& nCounter) {
    unsigned int nCount=nCounter++;
    if(nCount<8) _mm_pause();
    else if(nCount<16) {
        DelayCycles(nCount*80);
    } else if(nCount<48) SwitchToThread();
    else Sleep(0);
}
// Shared-lock guard: increments the count only while the exclusive bit is clear, with staged backoff.
// 0x00000001407F3760
Guard_1407F3760* sub_00000001407F3760(Guard_1407F3760* pThis,SharedLock_1407F3760* pLock) {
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
