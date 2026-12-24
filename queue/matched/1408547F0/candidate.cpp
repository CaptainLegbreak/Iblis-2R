extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const char g_000000014166C740[];   // 0x000000014166C740

struct sub_00000001408547F0_Block
{
    unsigned long long aWords[8];
};

struct sub_00000001408547F0_Tail
{
    char aData[8];
};

void WideString_000000014084FB80(sub_00000001408547F0_Tail* pDest, const sub_00000001408547F0_Tail* pSource);   // 0x000000014084FB80

struct sub_00000001408547F0_Object
{
    void* pVtbl;                          // 0x00
    sub_00000001408547F0_Block tBlock;        // 0x08
    sub_00000001408547F0_Tail tTail;          // 0x48
};

// 0x00000001408547F0
sub_00000001408547F0_Object* sub_00000001408547F0(const sub_00000001408547F0_Object* pSource, sub_00000001408547F0_Object* pDest)
{
    pDest->pVtbl = (char*)g_000000014162BCF0;
    pDest->tBlock = pSource->tBlock;
    WideString_000000014084FB80(&pDest->tTail, &pSource->tTail);
    pDest->pVtbl = (char*)g_000000014166C740;
    return pDest;
}
