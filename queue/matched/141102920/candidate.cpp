extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE5A8[];   // 0x00000001417BE5A8

struct Record_1410FE5D0
{
    char aData[0x8];   // 0x00
};

struct Object_141102920
{
    void** pVtable;          // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
    Record_1410FE5D0 tTail;    // 0x18
};

Record_1410FE5D0* sub_00000001410FE5D0(Record_1410FE5D0* pThis, const Record_1410FE5D0* pOther);   // 0x00000001410FE5D0

// 0x0000000141102920
Object_141102920* sub_0000000141102920(Object_141102920* pSrc, Object_141102920* pDst)
{
    pDst->pVtable = g_0000000141717548;
    pDst->p8 = pSrc->p8;
    void** pp10 = &pSrc->p10;
    void* p10 = *pp10;
    *pp10 = nullptr;
    pDst->p10 = p10;
    sub_00000001410FE5D0(&pDst->tTail, (const Record_1410FE5D0*)&pSrc->tTail);
    pDst->pVtable = g_00000001417BE5A8;
    return pDst;
}
