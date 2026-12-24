// Takes a node out of the two pending lists for reuse: the given node (unless it is held), or else the first node
// of one list, picking by queue time when asked to. Gives back its size from the pending total under the lock,
// frees its buffer, drops its shared reference and appends it to the free list. Returns it, or 0 when nothing is
// pending or the node is held.
#include <windows.h>
#include <intrin.h>

struct RefCount_140C22E20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Node_140C230E0
{
    void* pObject;                          // 0x00
    RefCount_140C22E20* pRep;               // 0x08
    int nSize;                              // 0x10
    void* pBuffer;                          // 0x18
    unsigned int nFlags;                    // 0x20, bit 0: on the second list, bit 1: held, not to be taken
    long long nQueuedTick;                  // 0x28
    Node_140C230E0* pNext;                  // 0x30
    Node_140C230E0* pPrev;                  // 0x38
};

extern Node_140C230E0* g_0000000141DBB9F0;   // 0x0000000141DBB9F0
extern Node_140C230E0* g_0000000141DBB9F8;   // 0x0000000141DBB9F8
extern Node_140C230E0* g_0000000141DBBA00;   // 0x0000000141DBBA00
extern Node_140C230E0* g_0000000141DBBA08;   // 0x0000000141DBBA08
extern Node_140C230E0* g_0000000141DBBA10;   // 0x0000000141DBBA10
extern Node_140C230E0* g_0000000141DBBA18;   // 0x0000000141DBBA18
extern void (*g_0000000141DBBA20)(void* pBuffer);   // 0x0000000141DBBA20
extern SRWLOCK g_0000000141DBBA28;   // 0x0000000141DBBA28
extern int g_0000000141D6B9E4;   // 0x0000000141D6B9E4
extern int g_0000000141D6B9E8;   // 0x0000000141D6B9E8

Node_140C230E0* sub_0000000140C230E0(void* pUnused, int bSecond);   // 0x0000000140C230E0
// non-original: LTCG dropped the unused first argument of sub_0000000140C230E0 (its few call sites are not in
// ltcg_dropped_args.json); passing the list head already in rcx reproduces the untouched register.
Node_140C230E0* sub_0000000140C23160(void* pUnused, Node_140C230E0* pNode);   // 0x0000000140C23160

// The body of sub_0000000140C230E0 for the first list, inlined where the list is a constant.
static __forceinline Node_140C230E0* TakeFirst_140C22E20()
{
    Node_140C230E0* pNode = g_0000000141DBB9F0;
    if (!pNode || (pNode->nFlags & 2))
        return 0;
    Node_140C230E0* pNext = pNode->pNext;
    g_0000000141DBB9F0 = pNext;
    if (pNext)
        pNext->pPrev = 0;
    else
        g_0000000141DBB9F8 = 0;
    pNode->pPrev = 0;
    pNode->pNext = 0;
    return pNode;
}

// 0x0000000140C22E20
Node_140C230E0* sub_0000000140C22E20(void* pThis, Node_140C230E0* pNode, int bByTime)
{
    if (!g_0000000141D6B9E8)
        return 0;
    Node_140C230E0* pTaken;
    if (!pNode)
    {
        Node_140C230E0* pSecond = g_0000000141DBBA00;
        Node_140C230E0* pFirst = g_0000000141DBB9F0;
        int bList = 0;
        if (pSecond)
        {
            if (!pFirst)
                bList = bByTime;
            else if (bByTime)
                bList = pSecond->nQueuedTick < pFirst->nQueuedTick;
        }
        if (bList)
            pTaken = sub_0000000140C230E0(pSecond, bList);
        else
            pTaken = TakeFirst_140C22E20();
        if (!pTaken || (pTaken->nFlags & 2))
            return 0;
    }
    else
    {
        if (pNode->nFlags & 2)
            return 0;
        pTaken = sub_0000000140C23160(pThis, pNode);
        if (!pTaken)
            return pTaken;
    }

    AcquireSRWLockExclusive(&g_0000000141DBBA28);
    g_0000000141D6B9E4 -= pTaken->nSize;
    ReleaseSRWLockExclusive(&g_0000000141DBBA28);
    if (pTaken->pBuffer)
    {
        g_0000000141DBBA20(pTaken->pBuffer);
        pTaken->pBuffer = 0;
    }
    RefCount_140C22E20* pRep = pTaken->pRep;
    pTaken->pObject = 0;
    pTaken->pRep = 0;
    if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
    if (!g_0000000141DBBA18)
        g_0000000141DBBA10 = pTaken;
    else
    {
        g_0000000141DBBA18->pNext = pTaken;
        pTaken->pPrev = g_0000000141DBBA18;
    }
    --g_0000000141D6B9E8;
    g_0000000141DBBA18 = pTaken;
    return pTaken;
}
