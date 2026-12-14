struct _RTL_SRW141E53128 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141E53128* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141E53128* pLock);

struct sub_0000000140044A80_Link
{
    sub_0000000140044A80_Link* pNext;
    sub_0000000140044A80_Link* pFirst;
    sub_0000000140044A80_Link* pLast;
};

struct sub_0000000140044A80_LockedList
{
    _RTL_SRW141E53128 lock;
    sub_0000000140044A80_Link head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140044A80_LockedList g_0000000141E53128; // 0x0000000141E53128
extern char g_0000000141E53130[];   // 0x0000000141E53130
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_1409B27B0
{
    sub_0000000140044A80_Link tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

void sub_00000001409B2B90(sub_0000000140044A80_Link* pHead, sub_0000000140044A80_Link* pNode);   // 0x00000001409B2B90

struct Iterator_1409B27B0 { sub_0000000140044A80_Link* pNode; };

inline Iterator_1409B27B0 Find_1409B27B0(unsigned long long nKey)
{
    sub_0000000140044A80_Link* pHead = (sub_0000000140044A80_Link*)g_0000000141E53130;
    sub_0000000140044A80_Link* pResult = pHead;
    sub_0000000140044A80_Link* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_1409B27B0*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_1409B27B0 it;
    if (pResult == pHead || nKey < ((Node_1409B27B0*)pResult)->nKey)
        it.pNode = &g_0000000141E53128.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x00000001409B27B0
void sub_00000001409B27B0(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141E53128.lock);
    if (nKey)
    {
        Iterator_1409B27B0 it = Find_1409B27B0(nKey);
        sub_0000000140044A80_Link* pFound = it.pNode;
        if (pFound != &g_0000000141E53128.head)
        {
            if (--((Node_1409B27B0*)pFound)->nRefs == 0)
                sub_00000001409B2B90((sub_0000000140044A80_Link*)g_0000000141E53130, pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141E53128.lock);
}
