extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern char g_000000014166FEE0[];   // 0x000000014166FEE0
struct sub_00000001408D9C00_Copy { const void* pVTable; unsigned char nValue; };

// 0x00000001408D9C00
sub_00000001408D9C00_Copy* sub_00000001408D9C00(char* pThis, sub_00000001408D9C00_Copy* pOut)
{
    pOut->pVTable = (const char*)g_000000014162BCF0;
    pOut->nValue = *(unsigned char*)(pThis + 8);
    pOut->pVTable = g_000000014166FEE0;
    return pOut;
}
