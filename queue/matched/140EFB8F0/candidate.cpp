extern int g_0000000141C48F60;   // 0x0000000141C48F60

void sub_0000000140776D20(void* dest, const void* source, long long length);   // 0x0000000140776D20

extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_mm_mfence, _InterlockedExchange)

struct Guard_1408CD130;
struct SharedLock_1408CD130;
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pThis,SharedLock_1408CD130* pLock);   // 0x00000001408CD130

// Holds a spin lock while it lives.
struct SpinGuard_140EFB8F0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140EFB8F0(long volatile* p) { sub_00000001408CD130(reinterpret_cast<Guard_1408CD130*>(this), (SharedLock_1408CD130*)((void*)p)); }
    __forceinline ~SpinGuard_140EFB8F0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};

// A bound call: an object and the function to call with it.
struct Delegate_140EFB8F0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08

    bool operator==(const Delegate_140EFB8F0& t) const { return pObject == t.pObject && pfnCall == t.pfnCall; }
};

struct Array_140EFB8F0
{
    typedef Delegate_140EFB8F0 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    // Index of the last element equal to tValue, searching from the back.
    __forceinline int FindLast(const Element& tValue) const
    {
        unsigned int nIndex = nSize;
        while (nIndex)
        {
            --nIndex;
            if (pData[nIndex] == tValue)
                return nIndex;
        }
        return g_0000000141C48F60;
    }

    __forceinline void RemoveAt(unsigned int nIndex)
    {
        unsigned int nNext = nIndex + 1;
        int nTail = nSize - nNext;
        if (nTail)
            sub_0000000140776D20(&pData[nIndex], &pData[nNext], (unsigned int)nTail * sizeof(Element));
        nSize = nTail + nIndex;
    }
};

struct Event_140EFB8F0
{
    Array_140EFB8F0 tHandlers;              // 0x00
    long volatile nLock;                    // 0x10
    volatile int nChanges;                           // 0x14
};

// Removes the last matching handler from the event under its lock (the counterpart of 0x1408D2B50).
// 0x0000000140EFB8F0
Event_140EFB8F0* sub_0000000140EFB8F0(Event_140EFB8F0* pThis, const Delegate_140EFB8F0* pHandler)
{
    SpinGuard_140EFB8F0 tGuard(&pThis->nLock);
    int nIndex = pThis->tHandlers.FindLast(*pHandler);
    if (nIndex != g_0000000141C48F60)
    {
        pThis->tHandlers.RemoveAt(nIndex);
        ++pThis->nChanges;
    }
    return pThis;
}
