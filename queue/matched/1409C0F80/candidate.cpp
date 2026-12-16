struct _RTL_SRW141E531F0 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141E531F0* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141E531F0* pLock);

struct sub_0000000140044DD0_Link
{
    sub_0000000140044DD0_Link* pNext;
    sub_0000000140044DD0_Link* pFirst;
    sub_0000000140044DD0_Link* pLast;
};

struct sub_0000000140044DD0_LockedList
{
    _RTL_SRW141E531F0 lock;
    sub_0000000140044DD0_Link head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140044DD0_LockedList g_0000000141E531F0; // 0x0000000141E531F0
struct Global_1415BDC00 { void* pHead; };
extern Global_1415BDC00 g_0000000141E531F8;   // 0x0000000141E531F8
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_1409C0F80
{
    sub_0000000140044DD0_Link tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

void sub_00000001409C1010(sub_0000000140044DD0_Link* pHead, sub_0000000140044DD0_Link* pNode);   // 0x00000001409C1010

struct Iterator_1409C0F80 { sub_0000000140044DD0_Link* pNode; };

inline Iterator_1409C0F80 Find_1409C0F80(unsigned long long nKey)
{
    sub_0000000140044DD0_Link* pHead = (sub_0000000140044DD0_Link*)&g_0000000141E531F8;
    sub_0000000140044DD0_Link* pResult = pHead;
    sub_0000000140044DD0_Link* pNode = pHead->pNext;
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
        sub_0000000140044DD0_Link* pFound = it.pNode;
        if (pFound != &g_0000000141E531F0.head)
        {
            if (--((Node_1409C0F80*)pFound)->nRefs == 0)
                sub_00000001409C1010((sub_0000000140044DD0_Link*)&g_0000000141E531F8, pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141E531F0.lock);
}
