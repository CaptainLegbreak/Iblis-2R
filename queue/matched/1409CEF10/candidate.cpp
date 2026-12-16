struct _RTL_SRW141E53358 { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRW141E53358* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRW141E53358* pLock);

struct sub_0000000140045390_Link
{
    sub_0000000140045390_Link* pNext;
    sub_0000000140045390_Link* pFirst;
    sub_0000000140045390_Link* pLast;
};

struct sub_0000000140045390_LockedList
{
    _RTL_SRW141E53358 lock;
    sub_0000000140045390_Link head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140045390_LockedList g_0000000141E53358; // 0x0000000141E53358
struct Global_1415BDFD0 { void* pHead; };
extern Global_1415BDFD0 g_0000000141E53360;   // 0x0000000141E53360
// The tree head, seen here under its own symbol: the find compares against it, the caller against the list member.

struct Node_1409CEF10
{
    sub_0000000140045390_Link tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

void sub_00000001409CEFA0(sub_0000000140045390_Link* pHead, sub_0000000140045390_Link* pNode);   // 0x00000001409CEFA0

struct Iterator_1409CEF10 { sub_0000000140045390_Link* pNode; };

inline Iterator_1409CEF10 Find_1409CEF10(unsigned long long nKey)
{
    sub_0000000140045390_Link* pHead = (sub_0000000140045390_Link*)&g_0000000141E53360;
    sub_0000000140045390_Link* pResult = pHead;
    sub_0000000140045390_Link* pNode = pHead->pNext;
    while (pNode)
    {
        if (!(((Node_1409CEF10*)pNode)->nKey < nKey))
        {
            pResult = pNode;
            pNode = pNode->pFirst;
        }
        else
            pNode = pNode->pLast;
    }
    Iterator_1409CEF10 it;
    if (pResult == pHead || nKey < ((Node_1409CEF10*)pResult)->nKey)
        it.pNode = &g_0000000141E53358.head;
    else
        it.pNode = pResult;
    return it;
}

// Drops one reference on the keyed node under the lock, erasing it at zero.
// 0x00000001409CEF10
void sub_00000001409CEF10(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141E53358.lock);
    if (nKey)
    {
        Iterator_1409CEF10 it = Find_1409CEF10(nKey);
        sub_0000000140045390_Link* pFound = it.pNode;
        if (pFound != &g_0000000141E53358.head)
        {
            if (--((Node_1409CEF10*)pFound)->nRefs == 0)
                sub_00000001409CEFA0((sub_0000000140045390_Link*)&g_0000000141E53360, pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141E53358.lock);
}
