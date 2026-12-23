struct _RTL_SRW141E531F0 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141E531F0* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141E531F0* pLock);

struct RBTree_1409C1010
{
    RBTree_1409C1010* pNext;
    RBTree_1409C1010* pFirst;
    RBTree_1409C1010* pLast;
};

struct sub_0000000140044DD0_LockedList
{
    _RTL_SRW141E531F0 lock;
    RBTree_1409C1010 head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140044DD0_LockedList g_0000000141E531F0; // 0x0000000141E531F0
struct Global_1415BDC00 { void* pHead; };
extern Global_1415BDC00 g_0000000141E531F8;   // 0x0000000141E531F8
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_1409C0F80
{
    RBTree_1409C1010 tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

struct RBNode_140820CD0;
RBNode_140820CD0* sub_00000001409C1010(RBTree_1409C1010* pTree, RBNode_140820CD0* pZ);   // 0x00000001409C1010

struct Iterator_1409C0F80 { RBTree_1409C1010* pNode; };

inline Iterator_1409C0F80 Find_1409C0F80(unsigned long long nKey)
{
    RBTree_1409C1010* pHead = (RBTree_1409C1010*)&g_0000000141E531F8;
    RBTree_1409C1010* pResult = pHead;
    RBTree_1409C1010* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_1409C0F80*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_1409C0F80 it;
    if (pResult == pHead || nKey < ((Node_1409C0F80*)pResult)->nKey)
        it.pNode = &g_0000000141E531F0.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x00000001409C0F80
void sub_00000001409C0F80(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141E531F0.lock);
    if (nKey)
    {
        Iterator_1409C0F80 it = Find_1409C0F80(nKey);
        RBTree_1409C1010* pFound = it.pNode;
        if (pFound != &g_0000000141E531F0.head)
        {
            if (--((Node_1409C0F80*)pFound)->nRefs == 0)
                sub_00000001409C1010((RBTree_1409C1010*)&g_0000000141E531F8, (RBNode_140820CD0*)pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141E531F0.lock);
}
