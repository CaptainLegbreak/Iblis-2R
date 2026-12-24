struct _RTL_SRW141D63E78 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141D63E78* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141D63E78* pLock);

struct RBTree_1410C3780
{
    RBTree_1410C3780* pNext;
    RBTree_1410C3780* pFirst;
    RBTree_1410C3780* pLast;
};

struct sub_00000001400449D0_LockedList
{
    _RTL_SRW141D63E78 lock;
    RBTree_1410C3780 head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_00000001400449D0_LockedList g_0000000141D63E78; // 0x0000000141D63E78
extern char g_0000000141D63E80[];   // 0x0000000141D63E80
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_14093FB60
{
    RBTree_1410C3780 tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

struct RBNode_1407AFBB0;
RBNode_1407AFBB0* sub_000000014093FF40(RBTree_1410C3780* pTree, RBNode_1407AFBB0* pZ);   // 0x000000014093FF40

struct Iterator_14093FB60 { RBTree_1410C3780* pNode; };

inline Iterator_14093FB60 Find_14093FB60(unsigned long long nKey)
{
    RBTree_1410C3780* pHead = (RBTree_1410C3780*)g_0000000141D63E80;
    RBTree_1410C3780* pResult = pHead;
    RBTree_1410C3780* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_14093FB60*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_14093FB60 it;
    if (pResult == pHead || nKey < ((Node_14093FB60*)pResult)->nKey)
        it.pNode = &g_0000000141D63E78.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x000000014093FB60
void sub_000000014093FB60(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141D63E78.lock);
    if (nKey)
    {
        Iterator_14093FB60 it = Find_14093FB60(nKey);
        RBTree_1410C3780* pFound = it.pNode;
        if (pFound != &g_0000000141D63E78.head)
        {
            if (--((Node_14093FB60*)pFound)->nRefs == 0)
                sub_000000014093FF40((RBTree_1410C3780*)g_0000000141D63E80, (RBNode_1407AFBB0*)pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141D63E78.lock);
}
