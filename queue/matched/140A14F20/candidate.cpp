struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Link_0000000140A14F20
{
    Link_0000000140A14F20* pNext;           // 0x00
    Link_0000000140A14F20* pPrev;           // 0x08
};

struct Lists_0000000140A14F20
{
    _RTL_SRWLOCK tLock;                     // 0x00
    char aUnk08[0x28 - 0x08];
    Link_0000000140A14F20 aLists[3];        // 0x28
    unsigned int nCurrent;                  // 0x58
};

// Moves a node to the end of the current list, under the lock.
// 0x0000000140A14F20
void sub_0000000140A14F20(Lists_0000000140A14F20* pThis, Link_0000000140A14F20* pNode)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    Link_0000000140A14F20* pList = &pThis->aLists[pThis->nCurrent];
    pNode->pPrev->pNext = pNode->pNext;
    pNode->pNext->pPrev = pNode->pPrev;
    pNode->pPrev = pList->pPrev;
    pNode->pNext = pList;
    pList->pPrev = pNode;
    pNode->pPrev->pNext = pNode;
    ReleaseSRWLockExclusive(&pThis->tLock);
}
