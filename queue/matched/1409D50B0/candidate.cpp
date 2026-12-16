struct _RTL_SRW142091C58 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW142091C58* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW142091C58* pLock);

struct sub_00000001400415F0_Link
{
    sub_00000001400415F0_Link* pNext;
    sub_00000001400415F0_Link* pFirst;
    sub_00000001400415F0_Link* pLast;
};

struct sub_00000001400415F0_LockedList
{
    _RTL_SRW142091C58 lock;
    sub_00000001400415F0_Link head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_00000001400415F0_LockedList g_0000000142091C58; // 0x0000000142091C58
extern char g_0000000142091C60[];   // 0x0000000142091C60
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_1409D50B0
{
    sub_00000001400415F0_Link tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

void sub_00000001409B2B90(sub_00000001400415F0_Link* pHead, sub_00000001400415F0_Link* pNode);   // 0x00000001409B2B90

struct Iterator_1409D50B0 { sub_00000001400415F0_Link* pNode; };

inline Iterator_1409D50B0 Find_1409D50B0(unsigned long long nKey)
{
    sub_00000001400415F0_Link* pHead = (sub_00000001400415F0_Link*)g_0000000142091C60;
    sub_00000001400415F0_Link* pResult = pHead;
    sub_00000001400415F0_Link* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_1409D50B0*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_1409D50B0 it;
    if (pResult == pHead || nKey < ((Node_1409D50B0*)pResult)->nKey)
        it.pNode = &g_0000000142091C58.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x00000001409D50B0
void sub_00000001409D50B0(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000142091C58.lock);
    if (nKey)
    {
        Iterator_1409D50B0 it = Find_1409D50B0(nKey);
        sub_00000001400415F0_Link* pFound = it.pNode;
        if (pFound != &g_0000000142091C58.head)
        {
            if (--((Node_1409D50B0*)pFound)->nRefs == 0)
                sub_00000001409B2B90((sub_00000001400415F0_Link*)g_0000000142091C60, pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000142091C58.lock);
}
