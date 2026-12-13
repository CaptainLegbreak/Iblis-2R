extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417A2FE0[];   // 0x00000001417A2FE0

struct Object_140D64E60
{
    void** pVtable;                 // 0x00
    void* p8;                       // 0x08
    void* p10;                      // 0x10
    void* pFirst;                   // 0x18
    void* pLast;                    // 0x20
    void* pEnd;                     // 0x28
    char pad_0030[0x8];             // 0x30
    int n38;                        // 0x38
};

// 0x0000000140D64E60
Object_140D64E60* sub_0000000140D64E60(Object_140D64E60* pSrc, Object_140D64E60* pDst)
{
    pDst->pVtable = g_0000000141717548;
    pDst->p8 = pSrc->p8;
    pDst->p10 = pSrc->p10;
    pDst->pFirst = pSrc->pFirst;
    pSrc->pFirst = nullptr;
    pDst->pLast = pSrc->pLast;
    pDst->pEnd = pSrc->pEnd;
    pSrc->pLast = nullptr;
    pSrc->pEnd = nullptr;
    pDst->n38 = pSrc->n38;
    pDst->pVtable = g_00000001417A2FE0;
    return pDst;
}
