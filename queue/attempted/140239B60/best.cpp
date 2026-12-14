struct Owner_140239B60;
void sub_000000014023A3B0(void* pList);   // 0x000000014023A3B0
extern void* g_0000000141723478[];   // 0x0000000141723478

struct Owner_140239B60
{
    void** pVtbl;                           // 0x00
    int nSize;                              // 0x08
    void* pHead;                            // 0x10
    unsigned long long nTail;               // 0x18
    int n20;                                // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
    int n38;                                // 0x38
    int n40;                                // 0x40
    int n44;                                // 0x44
};

// 0x0000000140239B60
Owner_140239B60* sub_0000000140239B60(Owner_140239B60* pThis)
{
    pThis->nSize = 0xdddddddd;
    pThis->pVtbl = g_0000000141723478;
    pThis->pHead = &pThis->pHead;
    unsigned long long nTag = (unsigned long long)&pThis->pHead | 1;
    pThis->nTail = 0;
    pThis->nTail = nTag;
    pThis->n28 = 0;
    pThis->p30 = 0;
    pThis->n38 = 0;
    pThis->n20 = 0;
    sub_000000014023A3B0(&pThis->nSize);
    pThis->pHead = &pThis->pHead;
    pThis->nTail = nTag;
    pThis->nSize = 0x18;
    pThis->n40 = -1;
    pThis->n44 = 0x2000;
    return pThis;
}
