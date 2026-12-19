// Takes an entry from a pool's lock-free free list. When the list is empty it allocates a new block under the
// pool's lock, records the block on the pool's block list and pushes each of its aligned entries on the free list.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Node_140C0B1D0
{
    Node_140C0B1D0* pNext;                  // 0x00
};

struct alignas(16) Head_140C0B1D0
{
    Node_140C0B1D0* pTop;                   // 0x00
    long long nTag;                         // 0x08
};

// 0x0000000140C0B1D0
static __declspec(noinline) Node_140C0B1D0* sub_0000000140C0B1D0(Head_140C0B1D0* pHead)
{
    Head_140C0B1D0 tCurrent = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, (long long*)&tCurrent);
    Head_140C0B1D0 tExpected = tCurrent;
    while (tExpected.pTop)
    {
        if (_InterlockedCompareExchange128((long long volatile*)pHead, tExpected.nTag + 1, (long long)tExpected.pTop->pNext, (long long*)&tExpected))
        {
            tExpected.pTop->pNext = nullptr;
            return tExpected.pTop;
        }
    }
    return nullptr;
}

inline Head_140C0B1D0 Load_140C0C2C0(Head_140C0B1D0* pHead)
{
    Head_140C0B1D0 tHead = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, (long long*)&tHead.pTop);
    return tHead;
}

// 0x0000000140C0C2C0
static __declspec(noinline) void sub_0000000140C0C2C0(Head_140C0B1D0* pHead, Node_140C0B1D0* pNode)
{
    Head_140C0B1D0 tOld = Load_140C0C2C0(pHead);
    do
    {
        pNode->pNext = tOld.pTop;
    } while (!_InterlockedCompareExchange128((long long volatile*)pHead, tOld.nTag + 1, (long long)pNode, (long long*)&tOld.pTop));
}
void* sub_0000000141585E48(unsigned long long nSize);   // 0x0000000141585E48
// iblis: differs only used here through its pointer-argument ABI

struct Pool_140C0BF80
{
    void** pVtbl;                           // 0x00
    char unk0x08[0x10 - 0x08];
    Head_140C0B1D0 tFree;                   // 0x10
    Head_140C0B1D0 tBlocks;                 // 0x20
    CRITICAL_SECTION tLock;                 // 0x30
    unsigned long long nEntriesPerBlock;    // 0x58
    unsigned long long nEntrySize;          // 0x60
    unsigned long long nAlignment;          // 0x68
    unsigned int nFlags;                    // 0x70
};

inline Node_140C0B1D0* Top_140C0BF80(Head_140C0B1D0* pHead)
{
    long long aHead[2] = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, aHead);
    return (Node_140C0B1D0*)aHead[0];
}

// 0x0000000140C0BF80
void* sub_0000000140C0BF80(Pool_140C0BF80* pThis)
{
    Node_140C0B1D0* pEntry = sub_0000000140C0B1D0(&pThis->tFree);
    while (!pEntry)
    {
        unsigned long long nCount = pThis->nEntriesPerBlock;
        EnterCriticalSection(&pThis->tLock);
        if (!Top_140C0BF80(&pThis->tFree))
        {
            unsigned long long nStride = (pThis->nEntrySize - 1 + pThis->nAlignment) & ~(pThis->nAlignment - 1);
            unsigned long long nSize = nStride * nCount + 8;
            void* pAllocation = sub_0000000141585E48(pThis->nAlignment + 0x18 + nSize);
            if (pAllocation)
            {
                char* pBlock = (char*)(((unsigned long long)pAllocation + 0x18) & ~0xFull);
                ((void**)pBlock)[-1] = pAllocation;
                if (pThis->nFlags & 1)
                    memset(pBlock, 0, pThis->nAlignment + nSize);
                sub_0000000140C0C2C0(&pThis->tBlocks, (Node_140C0B1D0*)pBlock);
                char* pItem = (char*)(((unsigned long long)pBlock + 8 + pThis->nAlignment - 1) & ~(pThis->nAlignment - 1));
                for (; nCount; --nCount)
                {
                    sub_0000000140C0C2C0(&pThis->tFree, (Node_140C0B1D0*)pItem);
                    pItem += nStride;
                }
            }
        }
        LeaveCriticalSection(&pThis->tLock);
        pEntry = sub_0000000140C0B1D0(&pThis->tFree);
    }
    if (pThis->nFlags & 2)
        memset(pEntry, 0, pThis->nEntrySize);
    return pEntry;
}
