typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558

struct ListNode_140B7A880
{
    void* pData;                   // 0x00
    ListNode_140B7A880* pNext;     // 0x08
};

// Appends a new node holding pData to the end of the list and returns the list's head (the new node when the list
// was empty), or null when the allocation fails.
// 0x0000000140B7A880
ListNode_140B7A880* sub_0000000140B7A880(ListNode_140B7A880* pHead, void* pData)
{
    ListNode_140B7A880* pNode = (ListNode_140B7A880*)gpfn_0000000141998558(sizeof(ListNode_140B7A880));
    if (!pNode)
        return 0;
    pNode->pNext = 0;
    pNode->pData = pData;
    if (!pHead)
        return pNode;
    ListNode_140B7A880* pLast = pHead;
    while (pLast->pNext)
        pLast = pLast->pNext;
    pLast->pNext = pNode;
    return pHead;
}
