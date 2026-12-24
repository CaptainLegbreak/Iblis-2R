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

typedef void* (__thiscall *AllocateFunction_1406FDA00)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    const AllocateFunction_1406FDA00 pfnAllocate = (*(AllocateFunction_1406FDA00**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}
static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct Element_1406FDA00
{
    int nNext;                              // 0x00
    char unk0x04[0x1BC];
};

struct IdPool_1406FDA00
{
    Element_1406FDA00* pElements;           // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C
    int nEnd;                               // 0x10
    int nFree;                              // 0x14
};
int sub_00000001406FDA00(IdPool_1406FDA00* pPool);   // 0x00000001406FDA00

struct Owner_1406F9080;
void sub_00000001406F0630(Element_1406FDA00* pElement, Owner_1406F9080* pOwner, void* pDesc);   // 0x00000001406F0630

struct Owner_1406F9080
{
    char aUnk000[0x4F0];
    int* pSlots;                            // 0x4F0
    char aUnk4F8[0x5F8 - 0x4F8];
    IdPool_1406FDA00 tPool;                 // 0x5F8

    int Add(void* pDesc);
};

// Takes a pooled element, sets it up from pDesc, and grows the per-element slot array when the pool grew.
// 0x00000001406F9080
int Owner_1406F9080::Add(void* pDesc)
{
    const int nOldCapacity = tPool.nCapacity;
    const int nIndex = sub_00000001406FDA00(&tPool);
    sub_00000001406F0630(&tPool.pElements[nIndex], this, pDesc);
    if (tPool.nCapacity > nOldCapacity)
    {
        int* pSlots_ = (int*)AllocMemory(tPool.nCapacity * (int)sizeof(int));
        memcpy(pSlots_, pSlots, nOldCapacity);   // the image copies nOldCapacity bytes, not slots
        FreeMemory(pSlots);
        pSlots = pSlots_;
    }
    return nIndex;
}
