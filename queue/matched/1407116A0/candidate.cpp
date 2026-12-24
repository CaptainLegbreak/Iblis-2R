struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430

static inline void FreeMemory_1406FD840(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static inline void* AllocMemory_1406FD840(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

#include <cstring>

// An array of 4-byte items with room for 128 in place; grows onto the heap by doubling.
struct InlineIntArray_1407116A0
{
    int aInline[128];                       // 0x000
    int* pData;                             // 0x200
    int nCapacity;                          // 0x208
    int nSize;                              // 0x20C
};

// 0x00000001407116A0
void sub_00000001407116A0(InlineIntArray_1407116A0* pArray, const int* pValue)
{
    if (pArray->nSize == pArray->nCapacity)
    {
        pArray->nCapacity *= 2;
        int* pNew = (int*)AllocMemory_1406FD840(pArray->nCapacity * 4);
        memcpy(pNew, pArray->pData, pArray->nSize * sizeof(int));
        if (pArray->pData != pArray->aInline)
            FreeMemory_1406FD840(pArray->pData);
        pArray->pData = pNew;
    }
    pArray->pData[pArray->nSize] = *pValue;
    ++pArray->nSize;
}
