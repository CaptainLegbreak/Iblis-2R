// Takes a node from the free list for a new request when the pool is running, under its lock: refuses when 0x1400
// nodes are out or the budget has no room for 200 more, files the node on one of the two active lists and counts it.
#include "D2Assert.h"

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_140C9EBB0
{
    char pad00[0x20];
    unsigned int nFlags;                    // 0x20, bit 1: held, not to be taken
    char pad24[0x28 - 0x24];
    unsigned long long nQueuedTick;         // 0x28
    Node_140C9EBB0* pNext;                  // 0x30
    Node_140C9EBB0* pPrev;                  // 0x38
};

void sub_0000000140C9EB10(void* pUnused, Node_140C9EBB0* pNode, int bSecond);   // 0x0000000140C9EB10

extern unsigned char g_0000000141EAADF8;   // 0x0000000141EAADF8
extern _RTL_SRWLOCK g_0000000141EAADE8;   // 0x0000000141EAADE8
extern Node_140C9EBB0* g_0000000141EAADD0;   // 0x0000000141EAADD0
extern Node_140C9EBB0* g_0000000141EAADD8;   // 0x0000000141EAADD8
extern int g_0000000141E5ADA8;   // 0x0000000141E5ADA8
extern unsigned int g_0000000141E5ADA4;   // 0x0000000141E5ADA4
extern unsigned int g_0000000141E5ADA0;   // 0x0000000141E5ADA0

static inline Node_140C9EBB0* PopFree_140C9E7D0()
{
    Node_140C9EBB0* pNode = g_0000000141EAADD0;
    if (!pNode || (pNode->nFlags & 2))
        return nullptr;
    g_0000000141EAADD0 = pNode->pNext;
    if (g_0000000141EAADD0)
        g_0000000141EAADD0->pPrev = nullptr;
    else
        g_0000000141EAADD8 = nullptr;
    pNode->pNext = nullptr;
    pNode->pPrev = nullptr;
    return pNode;
}

// 0x0000000140C9E7D0
Node_140C9EBB0* sub_0000000140C9E7D0(void* pUnused, void* pUnused2, int bSecond)
{
    if (!g_0000000141EAADF8)
        return nullptr;

    AcquireSRWLockExclusive(&g_0000000141EAADE8);
    if (g_0000000141E5ADA8 == 0x1400 || g_0000000141E5ADA4 + 200 > g_0000000141E5ADA0)
    {
        ReleaseSRWLockExclusive(&g_0000000141EAADE8);
        return nullptr;
    }

    Node_140C9EBB0* pNode = PopFree_140C9E7D0();
    sub_0000000140C9EB10(pUnused, pNode, bSecond);
    D2_ASSERT(pNode);
    ++g_0000000141E5ADA8;
    g_0000000141E5ADA4 += 200;
    ReleaseSRWLockExclusive(&g_0000000141EAADE8);
    return pNode;
}
