extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_000000014166CE38[];   // 0x000000014166CE38

struct sub_0000000140854900_Block
{
    unsigned long long aWords[8];
};

struct sub_00000001408547F0_Tail
{
    char aData[8];
};

void WideString_000000014084FB80(sub_00000001408547F0_Tail* pDest, const sub_00000001408547F0_Tail* pSource);   // 0x000000014084FB80

struct sub_0000000140854900_Object
{
    void* pVtbl;                          // 0x00
    sub_0000000140854900_Block tBlock;        // 0x08
    sub_00000001408547F0_Tail tTail;          // 0x48
};

// 0x0000000140854900
sub_0000000140854900_Object* sub_0000000140854900(const sub_0000000140854900_Object* pSource, sub_0000000140854900_Object* pDest)
{
    pDest->pVtbl = (char*)g_000000014162BCF0;
    pDest->tBlock = pSource->tBlock;
    WideString_000000014084FB80(&pDest->tTail, &pSource->tTail);
    pDest->pVtbl = g_000000014166CE38;
    return pDest;
}
