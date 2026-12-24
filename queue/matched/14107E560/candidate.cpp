extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0F38[];   // 0x00000001416D0F38

struct Record_14107A130
{
    char aData[0x8];   // 0x00
};

struct Object_14107E560
{
    void** pVtable;          // 0x00
    void* p8;                // 0x08
    void* p10;               // 0x10
    Record_14107A130 tTail;    // 0x18
};

Record_14107A130* sub_000000014107A130(Record_14107A130* pThis, const Record_14107A130* pOther);   // 0x000000014107A130

// 0x000000014107E560
Object_14107E560* sub_000000014107E560(Object_14107E560* pSrc, Object_14107E560* pDst)
{
    pDst->pVtable = g_000000014162B7F8;
    pDst->p8 = pSrc->p8;
    void** pp10 = &pSrc->p10;
    void* p10 = *pp10;
    *pp10 = nullptr;
    pDst->p10 = p10;
    sub_000000014107A130(&pDst->tTail, (const Record_14107A130*)&pSrc->tTail);
    pDst->pVtable = g_00000001416D0F38;
    return pDst;
}
