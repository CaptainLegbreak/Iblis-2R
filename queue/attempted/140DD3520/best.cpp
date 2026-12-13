struct ListNode_140DD3520 { ListNode_140DD3520* pNext; ListNode_140DD3520* pPrev; void* p10; };
struct Object_140DD3520
{
    void* pVtbl;                            // 0x000
    char pad008[0xA0];
    void* p0A8;                             // 0x0A8
    char pad0B0[0x168];
    ListNode_140DD3520 tList;               // 0x218
    void* p230;                             // 0x230
    char pad238[0x8];
    int n240;                               // 0x240
    int n244;                               // 0x244
    int n248;                               // 0x248
    int n24C;                               // 0x24C
};

extern char g_00000001417AABA0[]; // 0x00000001417AABA0
void sub_0000000140D903E0(Object_140DD3520* pThis); // 0x0000000140D903E0

// 0x0000000140DD3520
Object_140DD3520* sub_0000000140DD3520(Object_140DD3520* pThis)
{
    sub_0000000140D903E0(pThis);
    pThis->n248 = -1;
    pThis->n240 = 0;
    pThis->p0A8 = nullptr;
    pThis->pVtbl = g_00000001417AABA0;
    pThis->tList.pNext = &pThis->tList;
    pThis->tList.pPrev = &pThis->tList;
    pThis->tList.p10 = nullptr;
    pThis->n244 = 1;
    pThis->p230 = nullptr;
    pThis->n24C = 0;
    return pThis;
}
