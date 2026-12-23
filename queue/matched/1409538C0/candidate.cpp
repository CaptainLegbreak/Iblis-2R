
extern int g_0000000141D38140;   // 0x0000000141D38140

extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);

struct Guard_14093E9A0;
struct SharedLock_14093E9A0;
Guard_14093E9A0* SpinGuard_140F0F260(Guard_14093E9A0* pThis,SharedLock_14093E9A0* pLock);   // 0x000000014093E9A0

// Holds a spin lock while it lives.
struct SpinGuard_140944480
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_140944480(long volatile* p) { SpinGuard_140F0F260(reinterpret_cast<Guard_14093E9A0*>(this), (SharedLock_14093E9A0*)((void*)p)); }
    __forceinline ~SpinGuard_140944480()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};

void sub_00000001407E7E40(void* dest, const void* source, long long length);   // 0x00000001407E7E40

// A bound call: an object and the function to call with it.
struct Delegate_1409538C0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08

    void Clear() { pObject = nullptr; pfnCall = nullptr; }
    bool IsSet() const { return pObject || pfnCall; }
    bool operator==(const Delegate_1409538C0& t) const { return pObject == t.pObject && pfnCall == t.pfnCall; }
};

struct Array_1409538C0
{
    typedef Delegate_1409538C0 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline int FindLast(const Element& tValue) const
    {
        for (unsigned int i = nSize; i;)
        {
            const Element& tElement = pData[--i];
            if (tElement == tValue)
                return i;
        }
        return g_0000000141D38140;
    }

    __forceinline void RemoveRange(const unsigned int& nFirst, const unsigned int& nLast)
    {
        unsigned int nTail = nSize - nLast;
        if (nTail)
            sub_00000001407E7E40(&pData[nFirst], &pData[nLast], (long long)nTail * sizeof(Element));
        nSize = nTail + nFirst;
    }
};

struct Event_1409538C0
{
    char unk0x00[0x10];
    Array_1409538C0 tHandlers;              // 0x10
    long volatile nLock;                    // 0x20
    volatile int nVersion;                  // 0x24
};

// A connection of a handler to an event.
struct Connection_1409538C0
{
    char unk0x00[0x08];
    Event_1409538C0* pEvent;                // 0x08
    Delegate_1409538C0 tHandler;            // 0x10

    void Disconnect();
};

// Removes the handler from its event under the event's lock, then forgets it.
// 0x00000001409538C0
void Connection_1409538C0::Disconnect()
{
    if (Event_1409538C0* pTarget = pEvent)
    {
        if (tHandler.IsSet())
        {
            SpinGuard_140944480 tGuard(&pTarget->nLock);
            int nIndex = pTarget->tHandlers.FindLast(tHandler);
            if (nIndex != g_0000000141D38140)
            {
                pTarget->tHandlers.RemoveRange(nIndex, nIndex + 1);
                ++pTarget->nVersion;
            }
        }
    }
    tHandler.Clear();
}
