// Destroys a pool: frees every block of every group (taking each group's size times its block count off the
// running total), frees the extra block at +0x40, deletes the lock and frees the group array. Returns the pool.
#include <windows.h>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

static inline void FreeBlock_140F47650(void* p, int nTag)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, nTag);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, nTag);
}

struct Array_1407E4710;
void sub_00000001407E4710(Array_1407E4710* self);   // 0x00000001407E4710

struct Slot_140F47650
{
    void* pBlock;                           // 0x00
    void* pUnused;                          // 0x08
};

struct Group_140F47650
{
    int nSize;                              // 0x00
    Slot_140F47650* pSlots;                 // 0x08
    unsigned int nCount;                    // 0x10
};

struct Pool_140F47650
{
    Group_140F47650* pGroups;               // 0x00
    unsigned int nGroups;                   // 0x08
    CRITICAL_SECTION tLock;                 // 0x10
    int nTotal;                             // 0x38
    void* pExtra;                           // 0x40
};

// 0x0000000140F47650
Pool_140F47650* sub_0000000140F47650(Pool_140F47650* pPool)
{
    for (unsigned int i = 0; i < pPool->nGroups; ++i)
    {
        Group_140F47650* pGroup = &pPool->pGroups[i];
        for (unsigned int j = 0; j < pGroup->nCount; ++j)
        {
            if (pGroup->pSlots[j].pBlock)
                FreeBlock_140F47650(pGroup->pSlots[j].pBlock, 1);
            pGroup->pSlots[j].pBlock = 0;
        }
        pPool->nTotal -= pGroup->nCount * pGroup->nSize;
    }
    if (pPool->pExtra)
        FreeBlock_140F47650(pPool->pExtra, 3);
    pPool->pExtra = 0;
    DeleteCriticalSection(&pPool->tLock);
    sub_00000001407E4710(reinterpret_cast<Array_1407E4710*>(pPool));
    return pPool;
}
