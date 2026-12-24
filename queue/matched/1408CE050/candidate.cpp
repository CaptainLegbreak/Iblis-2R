extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Flags_1408CE050 { unsigned char nValue; unsigned char bA : 1; unsigned char bB : 1; unsigned char nRest : 6; };
struct Entry_1408CE050
{
    void* pBegin; void* pEnd; int n10; int n14; int n18; char aUnk1C[0xC]; int n28; char aUnk2C[4];
    int n30; Flags_1408CE050 tFlags; unsigned char b36; char aUnk37; void* p38; void* p40; void* p48; int n50; int n54; int n58;
};
struct Stack_1408CE050 { unsigned int nCount; Entry_1408CE050** ppEntries; };
// 0x00000001408CE050
void sub_00000001408CE050(Stack_1408CE050* pStack)
{
    if (!pStack->nCount)
        return;
    Entry_1408CE050* pEntry = pStack->ppEntries[pStack->nCount - 1];
    if (pEntry->pEnd != 0)
    {
        pEntry->pEnd = 0;
        pEntry->pBegin = 0;
    }
    pEntry->n10 = g_0000000141C48F60;
    pEntry->n14 = g_0000000141C48F60;
    pEntry->n18 = g_0000000141C48F60;
    pEntry->n28 = 0;
    pEntry->n30 = 0;
    pEntry->p38 = 0;
    pEntry->b36 = 0;
    pEntry->p40 = 0;
    pEntry->p48 = 0;
    Flags_1408CE050* pFlags = &pEntry->tFlags;
    if (pFlags)
    {
        pFlags->bA = 0;
        pFlags->bB = 0;
        pFlags->nValue = 0;
    }
    pEntry->n50 = 0;
    pEntry->n54 = g_0000000141C48F60;
    pEntry->n58 = g_0000000141C48F60;
    --pStack->nCount;
}
