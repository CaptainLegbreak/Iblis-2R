#include <intrin.h>
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

extern const char g_00000001417557E0[];   // 0x00000001417557E0

inline void* AllocateMemory(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// A counted block of memory (its deleting destructor is 0x1407E4870).
struct Object_1407E4870
{
    const void* pVtbl;              // 0x00
    volatile int nRefs;             // 0x08
    int n0C;                        // 0x0C
    int nMode;                      // 0x10, negative: the block below is owned; the rest is its size
    unsigned int nCapacity;         // 0x18 (rounded up to 16, with 16 spare)
    void* pBlock;                   // 0x20
};

struct Ref_1407E4A80
{
    Object_1407E4870* pObject;
};

// Makes a counted block holding a copy of nSize bytes from pSource (or zeroes), its last 16-byte row cleared;
// pResult refers to it, or is null when either allocation fails.
// 0x00000001407E4A80
Ref_1407E4A80* sub_00000001407E4A80(Ref_1407E4A80* pResult, const void* pSource, unsigned int nSize)
{
    unsigned int nCapacity = ((nSize <= 16 ? 16 : nSize) + 16) & 0xFFFFFFF0;
    char* pBlock = nCapacity ? (char*)AllocateMemory(nCapacity, 16) : nullptr;
    Object_1407E4870* pObject = (Object_1407E4870*)AllocateMemory(0x28, 8);
    if (pBlock && pObject)
    {
        unsigned long long* pTail = (unsigned long long*)(pBlock + (nSize & 0xFFFFFFF0));
        pTail[0] = 0;
        pTail[1] = 0;
        if (pSource)
            memcpy(pBlock, pSource, nSize);
        pObject->nRefs = 0;
        pObject->pVtbl = g_00000001417557E0;
        pObject->nMode = nSize | 0x80000000;
        pObject->n0C = 0;
        pObject->nCapacity = nCapacity;
        pObject->pBlock = pBlock;
        pResult->pObject = pObject;
        _InterlockedIncrement((volatile long*)&pObject->nRefs);
        return pResult;
    }
    if (pBlock)
        FreeMemory(pBlock);
    else if (pObject)
        FreeMemory(pObject);
    pResult->pObject = nullptr;
    return pResult;
}
