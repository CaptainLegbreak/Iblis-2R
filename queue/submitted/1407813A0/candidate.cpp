struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14076D540)(void* pMemory);
extern FreeHook_14076D540 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_14076D540)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076D540 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_14076D540(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_14076D540(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

#include <cstring>

// An array of 4-byte items with room for 128 in place; grows onto the heap by doubling.
struct InlineIntArray_1407813A0
{
    int aInline[128];                       // 0x000
    int* pData;                             // 0x200
    int nCapacity;                          // 0x208
    int nSize;                              // 0x20C
};

// 0x00000001407813A0
void sub_00000001407813A0(InlineIntArray_1407813A0* pArray, const int* pValue)
{
    if (pArray->nSize == pArray->nCapacity)
    {
        pArray->nCapacity *= 2;
        int* pNew = (int*)AllocMemory_14076D540(pArray->nCapacity * 4);
        memcpy(pNew, pArray->pData, pArray->nSize * sizeof(int));
        if (pArray->pData != pArray->aInline)
            FreeMemory_14076D540(pArray->pData);
        pArray->pData = pNew;
    }
    pArray->pData[pArray->nSize] = *pValue;
    ++pArray->nSize;
}
