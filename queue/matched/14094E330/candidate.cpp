struct _RTL_SRW141D63F40 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141D63F40* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141D63F40* pLock);

struct RBTree_14094E3C0
{
    RBTree_14094E3C0* pNext;
    RBTree_14094E3C0* pFirst;
    RBTree_14094E3C0* pLast;
};

struct sub_0000000140044D20_LockedList
{
    _RTL_SRW141D63F40 lock;
    RBTree_14094E3C0 head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140044D20_LockedList g_0000000141D63F40; // 0x0000000141D63F40
struct Global_14152F460 { void* pHead; };
extern Global_14152F460 g_0000000141D63F48;   // 0x0000000141D63F48
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_14094E330
{
    RBTree_14094E3C0 tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

struct RBNode_1407AFBB0;
RBNode_1407AFBB0* sub_000000014094E3C0(RBTree_14094E3C0* pTree, RBNode_1407AFBB0* pZ);   // 0x000000014094E3C0

struct Iterator_14094E330 { RBTree_14094E3C0* pNode; };

inline Iterator_14094E330 Find_14094E330(unsigned long long nKey)
{
    RBTree_14094E3C0* pHead = (RBTree_14094E3C0*)&g_0000000141D63F48;
    RBTree_14094E3C0* pResult = pHead;
    RBTree_14094E3C0* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_14094E330*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_14094E330 it;
    if (pResult == pHead || nKey < ((Node_14094E330*)pResult)->nKey)
        it.pNode = &g_0000000141D63F40.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x000000014094E330
void sub_000000014094E330(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141D63F40.lock);
    if (nKey)
    {
        Iterator_14094E330 it = Find_14094E330(nKey);
        RBTree_14094E3C0* pFound = it.pNode;
        if (pFound != &g_0000000141D63F40.head)
        {
            if (--((Node_14094E330*)pFound)->nRefs == 0)
                sub_000000014094E3C0((RBTree_14094E3C0*)&g_0000000141D63F48, (RBNode_1407AFBB0*)pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141D63F40.lock);
}
