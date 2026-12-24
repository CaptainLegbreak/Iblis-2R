// Removes a handler from the event under its lock: the last matching entry is replaced by the last entry.
extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct sub_0000000140E90910_Guard;
void sub_00000001408CD130(sub_0000000140E90910_Guard* pGuard, void* pMutex);   // 0x00000001408CD130
// Holds a spin lock while it lives.
struct SpinGuard_1408D2A70
{
    long volatile* pLock;
    __forceinline explicit SpinGuard_1408D2A70(long volatile* p) { sub_00000001408CD130(reinterpret_cast<sub_0000000140E90910_Guard*>(this), (void*)p); }
    __forceinline ~SpinGuard_1408D2A70()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_1408D2A70
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct Event_1408D2A70
{
    Delegate_1408D2A70* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    volatile int nVersion;                  // 0x14 (non-original: volatile keeps the load, add and store apart)
};
// 0x00000001408D2A70
Event_1408D2A70* sub_00000001408D2A70(Event_1408D2A70* pThis, const Delegate_1408D2A70* pHandler)
{
    SpinGuard_1408D2A70 tGuard(&pThis->nLock);
    unsigned int nCount = pThis->nSize;
    if (!nCount)
        return pThis;
    Delegate_1408D2A70* pItems = pThis->pData;
    for (unsigned int i = nCount; i;)
    {
        --i;
        if (pItems[i].pObject == pHandler->pObject && pItems[i].pfnCall == pHandler->pfnCall)
        {
            if (i != (unsigned int)g_0000000141C48F60)
            {
                unsigned int nLast = nCount - 1;
                pThis->nSize = nLast;
                if (i != nLast)
                {
                    char* pDst = reinterpret_cast<char*>(&pItems[i]);
                    const char* pSrc = reinterpret_cast<const char*>(&pItems[nLast]);
                    for (unsigned long long k = 0; k < sizeof(Delegate_1408D2A70); ++k)
                        pDst[k] = pSrc[k];
                }
                ++pThis->nVersion;
            }
            break;
        }
    }
    return pThis;
}
