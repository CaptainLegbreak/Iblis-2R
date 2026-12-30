// iblis: std:c++17
#include <new>

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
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

extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedCompareExchange(long volatile* pValue, long nNew, long nExpected);

// A bound call: an object and the function to call with it.
struct Delegate_1408D2B50
{
    void* pObject;                          // 0x00
    void* pfnCall;                          // 0x08
    __forceinline Delegate_1408D2B50(void* p, void* pfn) { pfnCall = pfn; pObject = sub_00000001402DCFB0(p); }
};
struct Event_1408D2B50
{
    char a00[0x18];
};
Event_1408D2B50* sub_00000001408D2B50(Event_1408D2B50* pThis, const Delegate_1408D2B50* pHandler);   // 0x00000001408D2B50
struct Object_140ECF100
{
    void* pVtbl;                            // 0x00
    int n08;                                // 0x08
    long volatile nRefs;                    // 0x0C
    char pad10[0x80];
    Event_1408D2B50 t90;                    // 0x90
    Event_1408D2B50 tA8;                    // 0xA8
};

// A counted pointer.
struct Ref_140ECF100
{
    Object_140ECF100* p;

    Ref_140ECF100(Object_140ECF100* pObject) : p(pObject) { if (p) _InterlockedIncrement(&p->nRefs); }
    Ref_140ECF100(const Ref_140ECF100& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }
};

struct Index_140ECF100
{
    int nIndex;

    Index_140ECF100(int n) : nIndex(n) {}
    Index_140ECF100(const Index_140ECF100& t) : nIndex(t.nIndex) {}
};

// A growable array: grown by half plus 8 when full.
struct Array_140ECF100
{
    typedef Ref_140ECF100 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline int Find(const Object_140ECF100* pObject) const
    {
        for (unsigned int i = 0; i < nSize; ++i)
        {
            if (pObject == pData[i].p)
                return i;
        }
        return g_0000000141C48F60;
    }
    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline Index_140ECF100 Add(Object_140ECF100*  pObject)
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
            new (pSlot) Element(pObject);
        return nIndex;
    }
};

struct D2Record140F537A0Strc;
void sub_0000000140ECF470(D2Record140F537A0Strc* pRecord);   // 0x0000000140ECF470
void sub_0000000140ECF270(void* pOwner);   // 0x0000000140ECF270
struct Owner_140ECF100;
void sub_0000000140ECF480(Owner_140ECF100* pOwner);   // 0x0000000140ECF480
struct Owner_140ECF100
{
    char pad00[0x18];
    void* p18;                              // 0x18
    char pad20[0x08];
    Array_140ECF100 tObjects;               // 0x28
    bool b38;                               // 0x38
};
// Adds an object to the owner's list, once, and has the owner told of its two events.
// 0x0000000140ECF100
bool sub_0000000140ECF100(Owner_140ECF100* pThis, Object_140ECF100* pObject)
{
    if (!pObject)
        return false;
    if (pThis->tObjects.Find(pObject) != g_0000000141C48F60)
        return true;
    if (pThis->tObjects.Add(pObject).nIndex == g_0000000141C48F60)
        return false;
    sub_00000001408D2B50(&pObject->t90, &Delegate_1408D2B50(pThis, &sub_0000000140ECF470));
    sub_00000001408D2B50(&pObject->tA8, &Delegate_1408D2B50(pThis, &sub_0000000140ECF270));
    sub_0000000140ECF480(pThis);
    pThis->b38 = false;
    return pThis->p18 != nullptr;
}
