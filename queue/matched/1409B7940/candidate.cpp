struct _RTL_SRW141E53190 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141E53190* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141E53190* pLock);

struct sub_0000000140044C40_Link
{
    sub_0000000140044C40_Link* pNext;
    sub_0000000140044C40_Link* pFirst;
    sub_0000000140044C40_Link* pLast;
};

struct sub_0000000140044C40_LockedList
{
    _RTL_SRW141E53190 lock;
    sub_0000000140044C40_Link head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140044C40_LockedList g_0000000141E53190; // 0x0000000141E53190
extern char g_0000000141E53198[];   // 0x0000000141E53198
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_1409B7940
{
    sub_0000000140044C40_Link tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

void sub_00000001409B2B90(sub_0000000140044C40_Link* pHead, sub_0000000140044C40_Link* pNode);   // 0x00000001409B2B90

struct Iterator_1409B7940 { sub_0000000140044C40_Link* pNode; };

inline Iterator_1409B7940 Find_1409B7940(unsigned long long nKey)
{
    sub_0000000140044C40_Link* pHead = (sub_0000000140044C40_Link*)g_0000000141E53198;
    sub_0000000140044C40_Link* pResult = pHead;
    sub_0000000140044C40_Link* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_1409B7940*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_1409B7940 it;
    if (pResult == pHead || nKey < ((Node_1409B7940*)pResult)->nKey)
        it.pNode = &g_0000000141E53190.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x00000001409B7940
void sub_00000001409B7940(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141E53190.lock);
    if (nKey)
    {
        Iterator_1409B7940 it = Find_1409B7940(nKey);
        sub_0000000140044C40_Link* pFound = it.pNode;
        if (pFound != &g_0000000141E53190.head)
        {
            if (--((Node_1409B7940*)pFound)->nRefs == 0)
                sub_00000001409B2B90((sub_0000000140044C40_Link*)g_0000000141E53198, pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141E53190.lock);
}
