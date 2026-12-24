// Takes a node from the free list for a new request when the pool is running, under its lock: refuses when 0x1400
// nodes are out or the budget has no room for 200 more, files the node on one of the two active lists and counts it.
#include "D2Assert.h"

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_140C230E0
{
    char pad00[0x20];
    unsigned int nFlags;                    // 0x20, bit 1: held, not to be taken
    char pad24[0x28 - 0x24];
    unsigned long long nQueuedTick;         // 0x28
    Node_140C230E0* pNext;                  // 0x30
    Node_140C230E0* pPrev;                  // 0x38
};

void sub_0000000140C23040(void* pUnused, Node_140C230E0* pNode, int bSecond);   // 0x0000000140C23040

extern unsigned char g_0000000141DBBA38;   // 0x0000000141DBBA38
extern _RTL_SRWLOCK g_0000000141DBBA28;   // 0x0000000141DBBA28
extern Node_140C230E0* g_0000000141DBBA10;   // 0x0000000141DBBA10
extern Node_140C230E0* g_0000000141DBBA18;   // 0x0000000141DBBA18
extern int g_0000000141D6B9E8;   // 0x0000000141D6B9E8
extern unsigned int g_0000000141D6B9E4;   // 0x0000000141D6B9E4
extern unsigned int g_0000000141D6B9E0;   // 0x0000000141D6B9E0

static inline Node_140C230E0* PopFree_140C22D00()
{
    Node_140C230E0* pNode = g_0000000141DBBA10;
    if (!pNode || (pNode->nFlags & 2))
        return nullptr;
    g_0000000141DBBA10 = pNode->pNext;
    if (g_0000000141DBBA10)
        g_0000000141DBBA10->pPrev = nullptr;
    else
        g_0000000141DBBA18 = nullptr;
    pNode->pNext = nullptr;
    pNode->pPrev = nullptr;
    return pNode;
}

// 0x0000000140C22D00
Node_140C230E0* sub_0000000140C22D00(void* pUnused, void* pUnused2, int bSecond)
{
    if (!g_0000000141DBBA38)
        return nullptr;

    AcquireSRWLockExclusive(&g_0000000141DBBA28);
    if (g_0000000141D6B9E8 == 0x1400 || g_0000000141D6B9E4 + 200 > g_0000000141D6B9E0)
    {
        ReleaseSRWLockExclusive(&g_0000000141DBBA28);
        return nullptr;
    }

    Node_140C230E0* pNode = PopFree_140C22D00();
    sub_0000000140C23040(pUnused, pNode, bSecond);
    D2_ASSERT(pNode);
    ++g_0000000141D6B9E8;
    g_0000000141D6B9E4 += 200;
    ReleaseSRWLockExclusive(&g_0000000141DBBA28);
    return pNode;
}
