typedef void* (*AllocFunc_140B00910)(unsigned long long nSize);
extern AllocFunc_140B00910 gpfn_00000001418A8548;   // 0x00000001418A8548

struct ListNode_140B00910
{
    void* pData;                   // 0x00
    ListNode_140B00910* pNext;     // 0x08
};

// Appends a new node holding pData to the end of the list and returns the list's head (the new node when the list
// was empty), or null when the allocation fails.
// 0x0000000140B00910
ListNode_140B00910* sub_0000000140B00910(ListNode_140B00910* pHead, void* pData)
{
    ListNode_140B00910* pNode = (ListNode_140B00910*)gpfn_00000001418A8548(sizeof(ListNode_140B00910));
    if (!pNode)
        return 0;
    pNode->pNext = 0;
    pNode->pData = pData;
    if (!pHead)
        return pNode;
    ListNode_140B00910* pLast = pHead;
    while (pLast->pNext)
        pLast = pLast->pNext;
    pLast->pNext = pNode;
    return pHead;
}
