#include <intrin.h>
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

extern const char g_00000001416686B0[];   // 0x00000001416686B0

inline void* AllocateMemory(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

inline void FreeMemory(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// A counted block of memory (its deleting destructor is 0x140773750).
struct Object_140773750
{
    const void* pVtbl;              // 0x00
    volatile int nRefs;             // 0x08
    int n0C;                        // 0x0C
    int nMode;                      // 0x10, negative: the block below is owned; the rest is its size
    unsigned int nCapacity;         // 0x18 (rounded up to 16, with 16 spare)
    void* pBlock;                   // 0x20
};

struct Ref_140773960
{
    Object_140773750* pObject;
};

// Makes a counted block holding a copy of nSize bytes from pSource (or zeroes), its last 16-byte row cleared;
// pResult refers to it, or is null when either allocation fails.
// 0x0000000140773960
Ref_140773960* sub_0000000140773960(Ref_140773960* pResult, const void* pSource, unsigned int nSize)
{
    unsigned int nCapacity = ((nSize <= 16 ? 16 : nSize) + 16) & 0xFFFFFFF0;
    char* pBlock = nCapacity ? (char*)AllocateMemory(nCapacity, 16) : nullptr;
    Object_140773750* pObject = (Object_140773750*)AllocateMemory(0x28, 8);
    if (pBlock && pObject)
    {
        unsigned long long* pTail = (unsigned long long*)(pBlock + (nSize & 0xFFFFFFF0));
        pTail[0] = 0;
        pTail[1] = 0;
        if (pSource)
            memcpy(pBlock, pSource, nSize);
        pObject->nRefs = 0;
        pObject->pVtbl = g_00000001416686B0;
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
