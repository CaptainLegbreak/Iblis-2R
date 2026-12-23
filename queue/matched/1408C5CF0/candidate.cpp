extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const char g_00000001417598C8[];   // 0x00000001417598C8

struct sub_00000001408C5CF0_Block
{
    unsigned long long aWords[8];
};

struct sub_00000001408C5CF0_Tail
{
    char aData[8];
};

void WideString_00000001408C1080(sub_00000001408C5CF0_Tail* pDest, const sub_00000001408C5CF0_Tail* pSource);   // 0x00000001408C1080

struct sub_00000001408C5CF0_Object
{
    void* pVtbl;                          // 0x00
    sub_00000001408C5CF0_Block tBlock;        // 0x08
    sub_00000001408C5CF0_Tail tTail;          // 0x48
};

// 0x00000001408C5CF0
sub_00000001408C5CF0_Object* sub_00000001408C5CF0(const sub_00000001408C5CF0_Object* pSource, sub_00000001408C5CF0_Object* pDest)
{
    pDest->pVtbl = (char*)g_0000000141717B20;
    pDest->tBlock = pSource->tBlock;
    WideString_00000001408C1080(&pDest->tTail, &pSource->tTail);
    pDest->pVtbl = (char*)g_00000001417598C8;
    return pDest;
}
