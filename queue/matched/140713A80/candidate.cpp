#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430
typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

typedef void* (__thiscall *AllocateFunction_140713A80)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    const AllocateFunction_140713A80 pfnAllocate = (*(AllocateFunction_140713A80**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}
static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct Element_140713A80
{
    int nNext;                              // 0x00
    char unk0x04[0x17C];
};

inline int MaxV(int a, int b) { return a > b ? a : b; }
inline int Grow(int n) { return n / 2 + n; }
inline const int& Max(const int& a, const int& b) { return a > b ? a : b; }
inline const int& Max2(const int& a, const int& b) { return b < a ? a : b; }

// An array whose free elements are linked by index; it grows by half.
struct IdPool_140713A80
{
    Element_140713A80* pElements;           // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C
    int nEnd;                               // 0x10
    int nFree;                              // 0x14
};

// Takes an element from the free list, growing the array when none is left, and returns its index.
// 0x0000000140713A80
int sub_0000000140713A80(IdPool_140713A80* pPool)
{
    if (pPool->nFree == -1)
    {
        const int nCapacity = Max(2, pPool->nCapacity + pPool->nCapacity / 2);
        Element_140713A80* pElements = (Element_140713A80*)AllocMemory(nCapacity * (int)sizeof(Element_140713A80));
        memset(pElements, 0, nCapacity * sizeof(Element_140713A80));
        memcpy(pElements, pPool->pElements, pPool->nCapacity * sizeof(Element_140713A80));
        pPool->nFree = pPool->nCapacity;
        for (int i = pPool->nCapacity; i < nCapacity - 1; ++i)
            pElements[i].nNext = i + 1;
        pElements[nCapacity - 1].nNext = -1;
        FreeMemory(pPool->pElements);
        pPool->pElements = pElements;
        pPool->nCapacity = nCapacity;
    }
    const int nIndex = pPool->nFree;
    pPool->nFree = pPool->pElements[nIndex].nNext;
    pPool->pElements[nIndex].nNext = nIndex;
    ++pPool->nCount;
    pPool->nEnd = Max(pPool->nEnd, nIndex + 1);
    return nIndex;
}
