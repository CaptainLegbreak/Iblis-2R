extern int g_0000000141D38140;   // 0x0000000141D38140

void sub_00000001407E7E40(void* dest, const void* source, long long length);   // 0x00000001407E7E40

extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_mm_mfence, _InterlockedExchange)

struct Guard_14093E9A0;
struct SharedLock_14093E9A0;
Guard_14093E9A0* sub_000000014093E9A0(Guard_14093E9A0* pThis,SharedLock_14093E9A0* pLock);   // 0x000000014093E9A0

// Holds a spin lock while it lives.
struct SpinGuard_140F7FC20
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140F7FC20(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<Guard_14093E9A0*>(this), (SharedLock_14093E9A0*)((void*)p)); }
    __forceinline ~SpinGuard_140F7FC20()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};

// A bound call: an object and the function to call with it.
struct Delegate_140F7FC20
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08

    bool operator==(const Delegate_140F7FC20& t) const { return pObject == t.pObject && pfnCall == t.pfnCall; }
};

struct Array_140F7FC20
{
    typedef Delegate_140F7FC20 Element;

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
        return g_0000000141D38140;
    }

    __forceinline void RemoveAt(unsigned int nIndex)
    {
        unsigned int nNext = nIndex + 1;
        int nTail = nSize - nNext;
        if (nTail)
            sub_00000001407E7E40(&pData[nIndex], &pData[nNext], (unsigned int)nTail * sizeof(Element));
        nSize = nTail + nIndex;
    }
};

struct Event_140F7FC20
{
    Array_140F7FC20 tHandlers;              // 0x00
    long volatile nLock;                    // 0x10
    volatile int nChanges;                           // 0x14
};

// Removes the last matching handler from the event under its lock (the counterpart of 0x140944480).
// 0x0000000140F7FC20
Event_140F7FC20* sub_0000000140F7FC20(Event_140F7FC20* pThis, const Delegate_140F7FC20* pHandler)
{
    SpinGuard_140F7FC20 tGuard(&pThis->nLock);
    int nIndex = pThis->tHandlers.FindLast(*pHandler);
    if (nIndex != g_0000000141D38140)
    {
        pThis->tHandlers.RemoveAt(nIndex);
        ++pThis->nChanges;
    }
    return pThis;
}
