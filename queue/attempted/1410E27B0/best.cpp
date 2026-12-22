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
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nValue);

struct Object_1410E27B0
{
    virtual void Release(int nFlags);
    long volatile nRefs;                    // 0x08
};

// A counted pointer.
struct Ref_1410E27B0
{
    Object_1410E27B0* p;

    Ref_1410E27B0(Object_1410E27B0* pObject) : p(pObject) { if (p) _InterlockedIncrement(&p->nRefs); }
    Ref_1410E27B0(const Ref_1410E27B0& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~Ref_1410E27B0()
    {
        Object_1410E27B0* pObject = p;
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        {
            pObject->Release(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObject, 0);
            else
                sub_00000001407E3030(pObject, 0);
        }
    }
};

struct Index_1410E27B0
{
    int nIndex;

    Index_1410E27B0(int n) : nIndex(n) {}
    Index_1410E27B0(const Index_1410E27B0& t) : nIndex(t.nIndex) {}
};

// A growable array: grown by half plus 8 when full.
struct Array_1410E27B0
{
    typedef Ref_1410E27B0 Element;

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

    __forceinline Index_1410E27B0 Add(const Element& tValue)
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

struct Owner_1410E27B0
{
    char aPad00[0x10];
    Array_1410E27B0 tArray;                 // 0x10
    Index_1410E27B0 sub_00000001410E27B0(Ref_1410E27B0 tRef);
};

// Appends a counted reference to the owner's list and returns its index, or the index that means none when memory
// runs out; the reference passed in is released.
// 0x00000001410E27B0
Index_1410E27B0 Owner_1410E27B0::sub_00000001410E27B0(Ref_1410E27B0 tRef)
{
    Index_1410E27B0 tIndex = tArray.Add(tRef);
    return tIndex;
}
