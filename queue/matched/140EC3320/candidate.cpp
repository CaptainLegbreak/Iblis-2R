// Destroys a pool: frees every block of every group (taking each group's size times its block count off the
// running total), frees the extra block at +0x40, deletes the lock and frees the group array. Returns the pool.
#include <windows.h>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10

static inline void FreeBlock_140EC3320(void* p, int nTag)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, nTag);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, nTag);
}

struct Array_1407735F0;
void sub_00000001407735F0(Array_1407735F0* self);   // 0x00000001407735F0

struct Slot_140EC3320
{
    void* pBlock;                           // 0x00
    void* pUnused;                          // 0x08
};

struct Group_140EC3320
{
    int nSize;                              // 0x00
    Slot_140EC3320* pSlots;                 // 0x08
    unsigned int nCount;                    // 0x10
};

struct Pool_140EC3320
{
    Group_140EC3320* pGroups;               // 0x00
    unsigned int nGroups;                   // 0x08
    CRITICAL_SECTION tLock;                 // 0x10
    int nTotal;                             // 0x38
    void* pExtra;                           // 0x40
};

// 0x0000000140EC3320
Pool_140EC3320* sub_0000000140EC3320(Pool_140EC3320* pPool)
{
    for (unsigned int i = 0; i < pPool->nGroups; ++i)
    {
        Group_140EC3320* pGroup = &pPool->pGroups[i];
        for (unsigned int j = 0; j < pGroup->nCount; ++j)
        {
            if (pGroup->pSlots[j].pBlock)
                FreeBlock_140EC3320(pGroup->pSlots[j].pBlock, 1);
            pGroup->pSlots[j].pBlock = 0;
        }
        pPool->nTotal -= pGroup->nCount * pGroup->nSize;
    }
    if (pPool->pExtra)
        FreeBlock_140EC3320(pPool->pExtra, 3);
    pPool->pExtra = 0;
    DeleteCriticalSection(&pPool->tLock);
    sub_00000001407735F0(reinterpret_cast<Array_1407735F0*>(pPool));
    return pPool;
}
