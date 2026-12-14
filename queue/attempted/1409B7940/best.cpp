struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140044A80_Link
{
    sub_0000000140044A80_Link* pNext;
    sub_0000000140044A80_Link* pFirst;
    sub_0000000140044A80_Link* pLast;
};

struct sub_0000000140044A80_LockedList
{
    _RTL_SRWLOCK lock;
    sub_0000000140044A80_Link head;
    bool bFlag;
    void* pUnknown28;
};

extern sub_0000000140044A80_LockedList g_0000000141E53190; // 0x0000000141E53190

struct Node_1409B7940
{
    sub_0000000140044A80_Link tLink;            // 0x00
    char aUnk18[8];                             // 0x18
    unsigned long long nKey;                    // 0x20
    char aUnk28[0x140];                         // 0x28
    int nRefs;                                  // 0x168
};

void sub_00000001409B2B90(sub_0000000140044A80_Link* pHead, sub_0000000140044A80_Link* pNode);   // 0x00000001409B2B90

struct Iterator_1409B7940 { sub_0000000140044A80_Link* pNode; };
inline Iterator_1409B7940 Find_1409B7940(unsigned long long nKey)
{
    sub_0000000140044A80_Link* pHead = &g_0000000141E53190.head;
    sub_0000000140044A80_Link* pResult = pHead;
    sub_0000000140044A80_Link* pNode = pHead->pNext;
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
        it.pNode = pHead;
    else
        it.pNode = pResult;
    return it;
}

// 0x00000001409B7940
void sub_00000001409B7940(void* pOwner, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&g_0000000141E53190.lock);
    if (nKey)
    {
        Iterator_1409B7940 it = Find_1409B7940(nKey);
        sub_0000000140044A80_Link* pFound = it.pNode;
        if (pFound != &g_0000000141E53190.head)
        {
            if (--((Node_1409B7940*)pFound)->nRefs == 0)
                sub_00000001409B2B90(&g_0000000141E53190.head, pFound);
        }
    }
    ReleaseSRWLockExclusive(&g_0000000141E53190.lock);
}
