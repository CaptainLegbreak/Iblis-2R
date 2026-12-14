struct Alloc_140A0CE00
{
    void* unk0x00;
    void* unk0x08;
    void (*pfnFree)(Alloc_140A0CE00* pAlloc, void* pMemory);   // 0x10
};

struct Obj_140A0CE00
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Alloc_140A0CE00* pAlloc;                // 0x10
    void* unk0x18;
    int n20;                                // 0x20
    void* p28;                              // 0x28
    char unk0x30[0x230 - 0x30];
    int n230;                               // 0x230
    void* p238;                             // 0x238
    char unk0x240[0x268 - 0x240];
    void* p268;                             // 0x268
    void* p270;                             // 0x270
    int n278;                               // 0x278
};

// 0x0000000140A0CE00
void sub_0000000140A0CE00(Obj_140A0CE00* pThis)
{
    Alloc_140A0CE00* pAlloc = pThis->pAlloc;
    pThis->n278 = 0;
    if (pThis->p28)
        pAlloc->pfnFree(pAlloc, pThis->p28);
    pThis->p28 = 0;
    pThis->n20 = 0;
    if (pThis->p270)
        pAlloc->pfnFree(pAlloc, pThis->p270);
    pThis->p270 = 0;
    pThis->p268 = 0;
    if (pThis->p238)
        pAlloc->pfnFree(pAlloc, pThis->p238);
    pThis->p238 = 0;
    pThis->n230 = 0;
    pThis->p08 = 0;
    pThis->p00 = 0;
    pAlloc->pfnFree(pAlloc, pThis);
}
