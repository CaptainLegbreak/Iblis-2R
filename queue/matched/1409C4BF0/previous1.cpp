struct _RTL_SRW141E53238 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141E53238* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141E53238* pLock);

struct sub_0000000140044EC0_Link
{
    sub_0000000140044EC0_Link* pNext;
    sub_0000000140044EC0_Link* pFirst;
    sub_0000000140044EC0_Link* pLast;
};

struct sub_0000000140044EC0_LockedList
{
    _RTL_SRW141E53238 lock;
    sub_0000000140044EC0_Link head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140044EC0_LockedList g_0000000141E53238; // 0x0000000141E53238
extern char g_0000000141E53240[];   // 0x0000000141E53240
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_1409C4BF0
{
    sub_0000000140044EC0_Link tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

void sub_00000001409B2B90(sub_0000000140044EC0_Link* pHead, sub_0000000140044EC0_Link* pNode);   // 0x00000001409B2B90

struct Iterator_1409C4BF0 { sub_0000000140044EC0_Link* pNode; };

inline Iterator_1409C4BF0 Find_1409C4BF0(unsigned long long nKey)
{
    sub_0000000140044EC0_Link* pHead = (sub_0000000140044EC0_Link*)g_0000000141E53240;
    sub_0000000140044EC0_Link* pResult = pHead;
    sub_0000000140044EC0_Link* pNode = pHead->pNext;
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
        sub_0000000140044EC0_Link* pFound = it.pNode;
        if (pFound != &g_0000000141E53238.head)
        {
            if (--((Node_1409C4BF0*)pFound)->nRefs == 0)
                sub_00000001409B2B90((sub_0000000140044EC0_Link*)g_0000000141E53240, pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141E53238.lock);
}
