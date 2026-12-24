struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Link_00000001409A2310
{
    Link_00000001409A2310* pNext;           // 0x00
    Link_00000001409A2310* pPrev;           // 0x08
};

struct Lists_00000001409A2310
{
    _RTL_SRWLOCK tLock;                     // 0x00
    char aUnk08[0x28 - 0x08];
    Link_00000001409A2310 aLists[3];        // 0x28
    unsigned int nCurrent;                  // 0x58
};

// Moves a node to the end of the current list, under the lock.
// 0x00000001409A2310
void sub_00000001409A2310(Lists_00000001409A2310* pThis, Link_00000001409A2310* pNode)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    Link_00000001409A2310* pList = &pThis->aLists[pThis->nCurrent];
    pNode->pPrev->pNext = pNode->pNext;
    pNode->pNext->pPrev = pNode->pPrev;
    pNode->pPrev = pList->pPrev;
    pNode->pNext = pList;
    pList->pPrev = pNode;
    pNode->pPrev->pNext = pNode;
    ReleaseSRWLockExclusive(&pThis->tLock);
}
