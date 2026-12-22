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

extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedCompareExchange(long volatile* pValue, long nNew, long nExpected);

struct Object_140941650
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
};

// A counted pointer.
struct Ref_140941650
{
    Object_140941650* p;

    Ref_140941650(Object_140941650* pObject) : p(pObject) { if (p) _InterlockedIncrement(&p->nRefs); }
    Ref_140941650(const Ref_140941650& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }
};

struct Index_140941650
{
    int nIndex;

    Index_140941650(int n) : nIndex(n) {}
    Index_140941650(const Index_140941650& t) : nIndex(t.nIndex) {}
};

// A growable array: grown by half plus 8 when full.
struct Array_140941650
{
    typedef Ref_140941650 Element;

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

    __forceinline Index_140941650 Add(const Element& tValue)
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

// Appends a counted reference to the list and returns its index, or the index that means none when memory runs out.
// 0x0000000140941650
Index_140941650* sub_0000000140941650(Array_140941650* pArray, Index_140941650* pIndex, const Ref_140941650* pRef)
// iblis: differs returns the index's address
{
    return new (pIndex) Index_140941650(pArray->Add(*pRef));
}
