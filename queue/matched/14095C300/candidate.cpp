struct _RTL_SRW141D640A8 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141D640A8* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141D640A8* pLock);

struct RBTree_14095C390
{
    RBTree_14095C390* pNext;
    RBTree_14095C390* pFirst;
    RBTree_14095C390* pLast;
};

struct sub_00000001400452E0_LockedList
{
    _RTL_SRW141D640A8 lock;
    RBTree_14095C390 head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_00000001400452E0_LockedList g_0000000141D640A8; // 0x0000000141D640A8
struct Global_14152F830 { void* pHead; };
extern Global_14152F830 g_0000000141D640B0;   // 0x0000000141D640B0
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_14095C300
{
    RBTree_14095C390 tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

struct RBNode_1407AFBB0;
RBNode_1407AFBB0* sub_000000014095C390(RBTree_14095C390* pTree, RBNode_1407AFBB0* pZ);   // 0x000000014095C390

struct Iterator_14095C300 { RBTree_14095C390* pNode; };

inline Iterator_14095C300 Find_14095C300(unsigned long long nKey)
{
    RBTree_14095C390* pHead = (RBTree_14095C390*)&g_0000000141D640B0;
    RBTree_14095C390* pResult = pHead;
    RBTree_14095C390* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_14095C300*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_14095C300 it;
    if (pResult == pHead || nKey < ((Node_14095C300*)pResult)->nKey)
        it.pNode = &g_0000000141D640A8.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x000000014095C300
void sub_000000014095C300(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141D640A8.lock);
    if (nKey)
    {
        Iterator_14095C300 it = Find_14095C300(nKey);
        RBTree_14095C390* pFound = it.pNode;
        if (pFound != &g_0000000141D640A8.head)
        {
            if (--((Node_14095C300*)pFound)->nRefs == 0)
                sub_000000014095C390((RBTree_14095C390*)&g_0000000141D640B0, (RBNode_1407AFBB0*)pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141D640A8.lock);
}
