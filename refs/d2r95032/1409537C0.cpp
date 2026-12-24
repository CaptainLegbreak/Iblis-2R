#include <new>

extern int g_0000000141D38140;   // 0x0000000141D38140

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);

struct Guard_14093E9A0;
struct SharedLock_14093E9A0;
Guard_14093E9A0* SpinGuard_140F0F260(Guard_14093E9A0* pThis,SharedLock_14093E9A0* pLock);   // 0x000000014093E9A0

// Holds a spin lock while it lives.
struct SpinGuard_1409537C0
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_1409537C0(long volatile* p) { SpinGuard_140F0F260(reinterpret_cast<Guard_14093E9A0*>(this), (SharedLock_14093E9A0*)((void*)p)); }
    __forceinline ~SpinGuard_1409537C0()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};

// A bound call: an object and the function to call with it.
struct Delegate_1409537C0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08

    Delegate_1409537C0() : pObject(nullptr), pfnCall(nullptr) {}
    Delegate_1409537C0(const Delegate_1409537C0& t) : pObject(nullptr), pfnCall(nullptr) { pfnCall = t.pfnCall; pObject = t.pObject; }
    Delegate_1409537C0(void* p, void (*pfn)(void*)) : pObject(p), pfnCall(pfn) {}
    Delegate_1409537C0& operator=(const Delegate_1409537C0& t) { pfnCall = t.pfnCall; pObject = t.pObject; return *this; }
    bool IsSet() const { return pObject || pfnCall; }
};

// A growable array: grown by half plus 8 when full.
struct Array_1409537C0
{
    typedef Delegate_1409537C0 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline int Add(const Element& tValue)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewSize = nIndex + 1;
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141D38140;
            }
            if (!SetCapacity(nGrow))
                return g_0000000141D38140;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Element(tValue);
        return nIndex;
    }
};

struct Event_1409537C0
{
    char pad0x00[0x10];
    Array_1409537C0 tHandlers;              // 0x10
    long volatile nLock;                    // 0x20

    __forceinline void Add(const Delegate_1409537C0& tHandler)
    {
        SpinGuard_1409537C0 tGuard(&nLock);
        tHandlers.Add(tHandler);
    }
};

struct Connection_1409538C0;
struct Connection_1409538C0
{
    void Disconnect();   // 0x00000001409538C0
};
void sub_0000000140953620(void* pObject);   // 0x0000000140953620

struct Holder_1409537C0
{
    void* pOwner;                           // 0x00
    Event_1409537C0* pEvent;                // 0x08
    Delegate_1409537C0 tHandler;            // 0x10
};

// Moves the holder's handler to its owner's event: leaves the one it was in, then binds and adds it.
// 0x00000001409537C0
void sub_00000001409537C0(Holder_1409537C0* pThis)
{
    (reinterpret_cast<Connection_1409538C0*>(pThis))->Disconnect();
    auto& tHandlerRef = pThis->tHandler;
    tHandlerRef = Delegate_1409537C0(pThis->pOwner, sub_0000000140953620);
    pThis->pEvent->Add(tHandlerRef);
}
