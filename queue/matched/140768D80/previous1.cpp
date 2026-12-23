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

typedef void* (__thiscall *AllocateFunction_14076D700)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
    const AllocateFunction_14076D700 pfnAllocate = (*(AllocateFunction_14076D700**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}
static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

struct Element_14076D700
{
    int nNext;                              // 0x00
    char unk0x04[0x1BC];
};


struct IdPool_14076D700
{
    Element_14076D700* pElements;           // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C
    int nEnd;                               // 0x10
    int nFree;                              // 0x14
};
int sub_000000014076D700(IdPool_14076D700* pPool);   // 0x000000014076D700

struct Owner_140768D80;
void sub_0000000140760330(Element_14076D700* pElement, Owner_140768D80* pOwner, void* pDesc);   // 0x0000000140760330

struct Owner_140768D80
{
    char aUnk000[0x4F0];
    int* pSlots;                            // 0x4F0
    char aUnk4F8[0x5F8 - 0x4F8];
    IdPool_14076D700 tPool;                 // 0x5F8

    int Add(void* pDesc);
};

// Takes a pooled element, sets it up from pDesc, and grows the per-element slot array when the pool grew.
// 0x0000000140768D80
int Owner_140768D80::Add(void* pDesc)
{
    const int nOldCapacity = tPool.nCapacity;
    const int nIndex = sub_000000014076D700(&tPool);
    sub_0000000140760330(&tPool.pElements[nIndex], this, pDesc);
    if (tPool.nCapacity > nOldCapacity)
    {
        int* pSlots_ = (int*)AllocMemory(tPool.nCapacity * (int)sizeof(int));
        memcpy(pSlots_, pSlots, nOldCapacity);   // the image copies nOldCapacity bytes, not slots
        FreeMemory(pSlots);
        pSlots = pSlots_;
    }
    return nIndex;
}
