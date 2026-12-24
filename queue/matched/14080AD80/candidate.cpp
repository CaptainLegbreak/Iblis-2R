// Removes an object from the owner's list (swapping in the last entry), shuts it down and returns its block to the
// global pool, all under the owner's lock.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00;
struct sub_0000000140041170_ListNode
{
    sub_0000000140041170_ListNode* pNext;   // 0x00
    sub_0000000140041170_ListNode* pPrev;   // 0x08
};
struct sub_0000000140B4D810_Object
{
    IAllocator_415AEB00* pAllocator;              // 0x00
    int nBlockSize;                               // 0x08
    int nChunkSize;                               // 0x0C
    int nAlign;                                   // 0x10
    sub_0000000140041170_ListNode tFree;                         // 0x18
    sub_0000000140041170_ListNode tUsed;                         // 0x28
    void* aSlots[8];                              // 0x38
    void* pMemory;                                // 0x78
    int nUnknown80;                               // 0x80
    int nCount;                                   // 0x84
    long long nUnknown88;                         // 0x88
    int nUnknown90;                               // 0x90
    int nState;                                   // 0x94
    _RTL_SRWLOCK tLock;                           // 0x98
};
extern sub_0000000140B4D810_Object g_0000000141D5FB00;   // 0x0000000141D5FB00
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Item_14080AD80;
void sub_00000001408A8280(Item_14080AD80* pItem);   // 0x00000001408A8280
void sub_00000001408A9D10(Item_14080AD80* pItem);   // 0x00000001408A9D10

struct Owner_14080AD80
{
    unsigned char pad00[0x1CF28];
    _RTL_SRWLOCK tLock;                     // 0x1CF38
    Item_14080AD80** pItems;                // 0x1CF40
    unsigned long long nItems;              // 0x1CF48
};

// 0x000000014080AD80
void sub_000000014080AD80(Owner_14080AD80* pOwner, Item_14080AD80* pItem)
{
    if (!pItem)
        return;
    AcquireSRWLockExclusive(&pOwner->tLock);
    unsigned long long nCount = pOwner->nItems;
    Item_14080AD80** pBegin = pOwner->pItems;
    Item_14080AD80** pEnd = pBegin + nCount;
    Item_14080AD80** p = pBegin;
    for (; p != pEnd; ++p)
        if (*p == pItem)
            break;
    if (p != pEnd)
    {
        Item_14080AD80** pLast = pEnd - 1;
        if (p != pLast)
        {
            *p = *pLast;
            nCount = pOwner->nItems;
        }
        pOwner->nItems = nCount - 1;
        sub_00000001408A8280(pItem);
        sub_00000001408A9D10(pItem);
        AcquireSRWLockExclusive(&g_0000000141D5FB00.tLock);
        sub_0000000140B4DDE0(&g_0000000141D5FB00, (char*)pItem);
        ReleaseSRWLockExclusive(&g_0000000141D5FB00.tLock);
    }
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
