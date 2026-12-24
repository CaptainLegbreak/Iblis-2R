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

extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedCompareExchange(long volatile* pValue, long nNew, long nExpected);

struct Object_1408CFDE0
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
};

// A counted pointer.
struct Ref_1408CFDE0
{
    Object_1408CFDE0* p;

    Ref_1408CFDE0(Object_1408CFDE0* pObject) : p(pObject) { if (p) _InterlockedIncrement(&p->nRefs); }
    Ref_1408CFDE0(const Ref_1408CFDE0& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }
};

struct Index_1408CFDE0
{
    int nIndex;

    Index_1408CFDE0(int n) : nIndex(n) {}
    Index_1408CFDE0(const Index_1408CFDE0& t) : nIndex(t.nIndex) {}
};

// A growable array: grown by half plus 8 when full.
struct Array_1408CFDE0
{
    typedef Ref_1408CFDE0 Element;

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

    __forceinline Index_1408CFDE0 Add(const Element& tValue)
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

// Appends a counted reference to the list and returns its index, or the index that means none when memory runs out.
// 0x00000001408CFDE0
Index_1408CFDE0* sub_00000001408CFDE0(Array_1408CFDE0* pArray, Index_1408CFDE0* pIndex, const Ref_1408CFDE0* pRef)
// iblis: differs returns the index's address
{
    return new (pIndex) Index_1408CFDE0(pArray->Add(*pRef));
}
