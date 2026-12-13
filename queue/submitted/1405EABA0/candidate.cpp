// Moves every node of the pending list in after the given node, and adds their count to the total.
struct ListNode_1405EABA0
{
    ListNode_1405EABA0* pNext;   // 0x00
    ListNode_1405EABA0* pPrev;   // 0x08
};

struct List_1405EABA0
{
    ListNode_1405EABA0 head;   // 0x00
    unsigned long long nCount;   // 0x10
};

extern List_1405EABA0 g_0000000141A03E68;   // 0x0000000141A03E68
extern unsigned long long g_00000001419F93D8;   // 0x00000001419F93D8

// 0x00000001405EABA0
void sub_00000001405EABA0(void* pUnused, ListNode_1405EABA0* pWhere)
{
    unsigned long long nCount = g_0000000141A03E68.nCount;
    if (nCount == 0)
        return;
    g_00000001419F93D8 += nCount;
    ListNode_1405EABA0* pLast = g_0000000141A03E68.head.pPrev;
    g_0000000141A03E68.nCount = 0;
    pLast->pNext->pPrev = &g_0000000141A03E68.head;
    g_0000000141A03E68.head.pNext->pPrev = pWhere;
    pWhere->pNext->pPrev = pLast;
    ListNode_1405EABA0* pOldNext = pWhere->pNext;
    pWhere->pNext = g_0000000141A03E68.head.pNext;
    g_0000000141A03E68.head.pNext = pLast->pNext;
    pLast->pNext = pOldNext;
}
