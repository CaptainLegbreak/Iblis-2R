#include <new>

extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);

struct Guard_1408CD130;
struct SharedLock_1408CD130;
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pThis,SharedLock_1408CD130* pLock);   // 0x00000001408CD130

// Holds a spin lock while it lives.
struct SpinGuard_1408D2B50
{
    long volatile* pLock;

    __forceinline explicit SpinGuard_1408D2B50(long volatile* p) { sub_00000001408CD130(reinterpret_cast<Guard_1408CD130*>(this), (SharedLock_1408CD130*)((void*)p)); }
    __forceinline ~SpinGuard_1408D2B50()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};

// A bound call: an object and the function to call with it.
struct Delegate_1408D2B50
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08

    Delegate_1408D2B50() : pObject(nullptr), pfnCall(nullptr) {}
    Delegate_1408D2B50(const Delegate_1408D2B50& t) : pObject(nullptr), pfnCall(nullptr) { pfnCall = t.pfnCall; pObject = t.pObject; }
    bool IsSet() const { return pObject || pfnCall; }
};

// A growable array: grown by half plus 8 when full.
struct Array_1408D2B50
{
    typedef Delegate_1408D2B50 Element;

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
                    return g_0000000141C48F60;
            }
            if (!SetCapacity(nGrow))
                return g_0000000141C48F60;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Element(tValue);
        return nIndex;
    }
};

struct Event_1408D2B50
{
    Array_1408D2B50 tHandlers;              // 0x00
    long volatile nLock;                    // 0x10
};

// Adds a handler to the event under its lock, unless the handler is empty.
// 0x00000001408D2B50
Event_1408D2B50* sub_00000001408D2B50(Event_1408D2B50* pThis, const Delegate_1408D2B50* pHandler)
{
    if (!pHandler->IsSet())
        return pThis;
    SpinGuard_1408D2B50 tGuard(&pThis->nLock);
    pThis->tHandlers.Add(*pHandler);
    return pThis;
}
