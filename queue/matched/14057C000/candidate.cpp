// Moves every node of the pending list in after the given node, and adds their count to the total.
struct ListNode_14057C000
{
    ListNode_14057C000* pNext;   // 0x00
    ListNode_14057C000* pPrev;   // 0x08
};

struct List_14057C000
{
    ListNode_14057C000 head;   // 0x00
    unsigned long long nCount;   // 0x10
};

extern List_14057C000 g_0000000141915818;   // 0x0000000141915818
extern unsigned long long g_0000000141914C88;   // 0x0000000141914C88

// 0x000000014057C000
void sub_000000014057C000(void* pUnused, ListNode_14057C000* pWhere)
{
    unsigned long long nCount = g_0000000141915818.nCount;
    if (nCount == 0)
        return;
    g_0000000141914C88 += nCount;
    ListNode_14057C000* pLast = g_0000000141915818.head.pPrev;
    g_0000000141915818.nCount = 0;
    pLast->pNext->pPrev = &g_0000000141915818.head;
    g_0000000141915818.head.pNext->pPrev = pWhere;
    pWhere->pNext->pPrev = pLast;
    ListNode_14057C000* pOldNext = pWhere->pNext;
    pWhere->pNext = g_0000000141915818.head.pNext;
    g_0000000141915818.head.pNext = pLast->pNext;
    pLast->pNext = pOldNext;
}
