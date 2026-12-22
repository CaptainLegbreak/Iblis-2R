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

// A bound call: an object and the function to call with it.
struct Delegate_140F0F2C0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08

    Delegate_140F0F2C0() : pObject(nullptr), pfnCall(nullptr) {}
    Delegate_140F0F2C0(const Delegate_140F0F2C0& t) : pObject(nullptr), pfnCall(nullptr) { pfnCall = t.pfnCall; pObject = t.pObject; }
    bool IsSet() const { return pObject || pfnCall; }
};

struct Index_140F0F2C0
{
    int nIndex;

    Index_140F0F2C0(int n) : nIndex(n) {}
    Index_140F0F2C0(const Index_140F0F2C0& t) : nIndex(t.nIndex) {}
};

// A growable array: grown by half plus 8 when full.
struct Array_140F0F2C0
{
    typedef Delegate_140F0F2C0 Element;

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

    __forceinline Index_140F0F2C0 Add(const Element& tValue)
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

// Appends a bound call to the list and returns its index, or the index that means none when memory runs out.
// 0x0000000140F0F2C0
Index_140F0F2C0* sub_0000000140F0F2C0(Array_140F0F2C0* pArray, Index_140F0F2C0* pIndex, const Delegate_140F0F2C0* pDelegate)
{
    return new (pIndex) Index_140F0F2C0(pArray->Add(*pDelegate));
}
