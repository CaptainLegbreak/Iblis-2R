#include <atomic>
#include <intrin.h>
#include <new>

extern int g_0000000141C48F60; // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;                                                         // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771CE0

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


struct Object_14105E4E0
{
    virtual void Release(int nFlags);
    long volatile nRefs; // 0x08
};

// A counted pointer.
struct Ref_14105E4E0
{
    Object_14105E4E0* p;

    Ref_14105E4E0(Object_14105E4E0* pObject)
        : p(pObject)
    {
        if (p)
            (++(*(std::atomic<int>*)(&p->nRefs)));
    }
    Ref_14105E4E0(const Ref_14105E4E0& t)
        : p(t.p)
    {
        if (p)
            (++(*(std::atomic<int>*)(&p->nRefs)));
    }
    ~Ref_14105E4E0()
    {
        Object_14105E4E0* pObject = p;
        if (pObject && ((*(std::atomic<int>*)(&pObject->nRefs))--) == 1)
        {
            pObject->Release(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pObject, 0);
            else
                sub_0000000140771F10(pObject, 0);
        }
    }
};

struct Index_14105E4E0
{
    int nIndex;

    Index_14105E4E0(int n)
        : nIndex(n)
    {
    }
    Index_14105E4E0(const Index_14105E4E0& t)
        : nIndex(t.nIndex)
    {
    }
};

// A growable array: grown by half plus 8 when full.
struct Array_14105E4E0
{
    typedef Ref_14105E4E0 Element;

    Element* pData;         // 0x00
    unsigned int nSize;     // 0x08
    unsigned int nCapacity; // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline Index_14105E4E0 Add(const Element& tValue)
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

struct Owner_14105E4E0
{
    char aPad00[0x10];
    Array_14105E4E0 tArray; // 0x10
    Index_14105E4E0 sub_000000014105E4E0(Ref_14105E4E0 tRef);
};

// Appends a counted reference to the owner's list and returns its index, or the index that means none when memory
// runs out; the reference passed in is released.
// 0x000000014105E4E0
Index_14105E4E0 Owner_14105E4E0::sub_000000014105E4E0(Ref_14105E4E0 tRef)
{
    Index_14105E4E0 tIndex = tArray.Add(tRef);
    return tIndex;
}
