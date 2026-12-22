// Removes a handler from the event under its lock: the last matching entry is replaced by the last entry.
extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)
extern int g_0000000141D38140;   // 0x0000000141D38140
struct sub_0000000140F14C40_Guard;
void sub_000000014093E9A0(sub_0000000140F14C40_Guard* pGuard, void* pMutex);   // 0x000000014093E9A0
// Holds a spin lock while it lives.
struct SpinGuard_1409443A0
{
    long volatile* pLock;
    __forceinline explicit SpinGuard_1409443A0(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<sub_0000000140F14C40_Guard*>(this), (void*)p); }
    __forceinline ~SpinGuard_1409443A0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_1409443A0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct Event_1409443A0
{
    Delegate_1409443A0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    volatile int nVersion;                  // 0x14 (non-original: volatile keeps the load, add and store apart)
};
// 0x00000001409443A0
Event_1409443A0* sub_00000001409443A0(Event_1409443A0* pThis, const Delegate_1409443A0* pHandler)
{
    SpinGuard_1409443A0 tGuard(&pThis->nLock);
    unsigned int nCount = pThis->nSize;
    if (!nCount)
        return pThis;
    Delegate_1409443A0* pItems = pThis->pData;
    for (unsigned int i = nCount; i;)
    {
        --i;
        if (pItems[i].pObject == pHandler->pObject && pItems[i].pfnCall == pHandler->pfnCall)
        {
            if (i != (unsigned int)g_0000000141D38140)
            {
                unsigned int nLast = nCount - 1;
                pThis->nSize = nLast;
                if (i != nLast)
                {
                    char* pDst = reinterpret_cast<char*>(&pItems[i]);
                    const char* pSrc = reinterpret_cast<const char*>(&pItems[nLast]);
                    for (unsigned long long k = 0; k < sizeof(Delegate_1409443A0); ++k)
                        pDst[k] = pSrc[k];
                }
                ++pThis->nVersion;
            }
            break;
        }
    }
    return pThis;
}
