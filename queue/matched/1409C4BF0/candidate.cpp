struct _RTL_SRW141E53238 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141E53238* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141E53238* pLock);

struct RBTree_141147DC0
{
    RBTree_141147DC0* pNext;
    RBTree_141147DC0* pFirst;
    RBTree_141147DC0* pLast;
};

struct sub_0000000140044EC0_LockedList
{
    _RTL_SRW141E53238 lock;
    RBTree_141147DC0 head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140044EC0_LockedList g_0000000141E53238; // 0x0000000141E53238
extern char g_0000000141E53240[];   // 0x0000000141E53240
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_1409C4BF0
{
    RBTree_141147DC0 tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

struct RBNode_140820CD0;
RBNode_140820CD0* sub_00000001409B2B90(RBTree_141147DC0* pTree, RBNode_140820CD0* pZ);   // 0x00000001409B2B90

struct Iterator_1409C4BF0 { RBTree_141147DC0* pNode; };

inline Iterator_1409C4BF0 Find_1409C4BF0(unsigned long long nKey)
{
    RBTree_141147DC0* pHead = (RBTree_141147DC0*)g_0000000141E53240;
    RBTree_141147DC0* pResult = pHead;
    RBTree_141147DC0* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_1409C4BF0*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_1409C4BF0 it;
    if (pResult == pHead || nKey < ((Node_1409C4BF0*)pResult)->nKey)
        it.pNode = &g_0000000141E53238.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x00000001409C4BF0
void sub_00000001409C4BF0(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141E53238.lock);
    if (nKey)
    {
        Iterator_1409C4BF0 it = Find_1409C4BF0(nKey);
        RBTree_141147DC0* pFound = it.pNode;
        if (pFound != &g_0000000141E53238.head)
        {
            if (--((Node_1409C4BF0*)pFound)->nRefs == 0)
                sub_00000001409B2B90((RBTree_141147DC0*)g_0000000141E53240, (RBNode_140820CD0*)pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141E53238.lock);
}
