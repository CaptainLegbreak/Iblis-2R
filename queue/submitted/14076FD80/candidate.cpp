#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocHook_14076D540)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076D540 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
typedef void (*FreeHook_14076D490)(void* pMemory);
extern FreeHook_14076D490 g_0000000141EF86A0;   // 0x0000000141EF86A0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

typedef void* (__thiscall *AllocateFunction_14076FD80)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
    const AllocateFunction_14076FD80 pfnAllocate = (*(AllocateFunction_14076FD80**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}

struct Element_14076FD80
{
    char unk0x00[0x0C];
    int nNext;                              // 0x0C
};

inline const int& Max(const int& a, const int& b) { return a > b ? a : b; }

// An array whose free elements are linked by index; it grows by half.
struct IdPool_14076FD80
{
    Element_14076FD80* pElements;           // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C
    int nEnd;                               // 0x10
    int nFree;                              // 0x14
};

// Takes an element from the free list, growing the array when none is left, and returns its index.
// 0x000000014076FD80
int sub_000000014076FD80(IdPool_14076FD80* pPool)
{
    if (pPool->nFree == -1)
    {
        const int nCapacity = Max(2, pPool->nCapacity + pPool->nCapacity / 2);
        Element_14076FD80* pElements = (Element_14076FD80*)AllocMemory(nCapacity * (int)sizeof(Element_14076FD80));
        memset(pElements, 0, nCapacity * sizeof(Element_14076FD80));
        memcpy(pElements, pPool->pElements, pPool->nCapacity * sizeof(Element_14076FD80));
        pPool->nFree = pPool->nCapacity;
        for (int i = pPool->nCapacity; i < nCapacity - 1; ++i)
            pElements[i].nNext = i + 1;
        // non-original: the hook is read before the chain is ended, which is the order the original's code has.
        const FreeHook_14076D490 pfnFree = g_0000000141EF86A0;
        pElements[nCapacity - 1].nNext = -1;
        void* const pOld = pPool->pElements;
        if (pfnFree)
            pfnFree(pOld);
        else
            sub_0000000140BB4BD0()->Free(pOld);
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
