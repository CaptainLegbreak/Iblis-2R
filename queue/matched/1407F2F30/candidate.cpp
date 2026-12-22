#include <string.h>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs it stands in for the allocation hook, with the hook's arguments
typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void FreeMemory_1407F2F30(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}
__forceinline void* AllocMemory_1407F2F30(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 8, 0);
    return sub_00000001407E2F70(nSize, 8, 0);
}
__forceinline void* ReallocMemory_1407F2F30(void* pMemory, unsigned long long nSize)
{
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}

// A growable array of 0x58-byte elements that keeps its first element inside itself.
struct SmallArray_1407F2F30
{
    struct Element
    {
        unsigned char aData[0x58];
    };
    struct Heap
    {
        Element* pElements;                 // 0x08
        unsigned int nCapacity;             // 0x10
    };

    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[1 * sizeof(Element) + 3];
    };

    __forceinline Element* Inline() { return (Element*)(((unsigned long long)aInline + 3) & ~3ull); }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline Element* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : Inline(); }

    bool sub_00000001407F2F30(unsigned int nNew);
};

// Moves the elements to storage for nNew of them: back inside when one fits, otherwise on the heap.
// 0x00000001407F2F30
bool SmallArray_1407F2F30::sub_00000001407F2F30(unsigned int nNew)
{
    unsigned int nOld = nCountAndFlag;
    bool bHeap = (nOld >> 31) != 0;
    if (nNew <= 1)
    {
        if (bHeap)
        {
            Element* pOld = Elements();
            memcpy(Inline(), pOld, (unsigned long long)Count() * sizeof(Element));
            if (pOld)
                FreeMemory_1407F2F30(pOld);
            nCountAndFlag &= 0x7FFFFFFF;
        }
        return true;
    }
    unsigned long long nSize = (unsigned long long)nNew * sizeof(Element);
    Element* pNew;
    if (bHeap)
    {
        if (!nSize)
        {
            Element* pOld = Elements();
            if (pOld)
                FreeMemory_1407F2F30(pOld);
            nCountAndFlag &= 0x7FFFFFFF;
            return true;
        }
        pNew = (Element*)ReallocMemory_1407F2F30(Elements(), nSize);
        if (!pNew)
            return false;
    }
    else
    {
        void* pMemory = AllocMemory_1407F2F30(nSize);
        pNew = (Element*)pMemory;
        if (!pNew)
            return false;
        memcpy(pMemory, Inline(), (unsigned long long)Count() * sizeof(Element));
    }
    nCountAndFlag |= 0x80000000;
    tHeap.pElements = pNew;
    tHeap.nCapacity = nNew;
    return true;
}
