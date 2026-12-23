extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern char g_0000000141759FD0[];   // 0x0000000141759FD0

struct sub_00000001408C5E00_Block
{
    unsigned long long aWords[8];
};

struct sub_00000001408C5CF0_Tail
{
    char aData[8];
};

void WideString_00000001408C1080(sub_00000001408C5CF0_Tail* pDest, const sub_00000001408C5CF0_Tail* pSource);   // 0x00000001408C1080

struct sub_00000001408C5E00_Object
{
    void* pVtbl;                          // 0x00
    sub_00000001408C5E00_Block tBlock;        // 0x08
    sub_00000001408C5CF0_Tail tTail;          // 0x48
};

// 0x00000001408C5E00
sub_00000001408C5E00_Object* sub_00000001408C5E00(const sub_00000001408C5E00_Object* pSource, sub_00000001408C5E00_Object* pDest)
{
    pDest->pVtbl = (char*)g_0000000141717B20;
    pDest->tBlock = pSource->tBlock;
    WideString_00000001408C1080(&pDest->tTail, &pSource->tTail);
    pDest->pVtbl = g_0000000141759FD0;
    return pDest;
}
