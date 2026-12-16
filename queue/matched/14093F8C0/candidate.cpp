extern int g_0000000141D38140;   // 0x0000000141D38140
struct Flags_14093F8C0 { unsigned char nValue; unsigned char bA : 1; unsigned char bB : 1; unsigned char nRest : 6; };
struct Entry_14093F8C0
{
    void* pBegin; void* pEnd; int n10; int n14; int n18; char aUnk1C[0xC]; int n28; char aUnk2C[4];
    int n30; Flags_14093F8C0 tFlags; unsigned char b36; char aUnk37; void* p38; void* p40; void* p48; int n50; int n54; int n58;
};
struct Stack_14093F8C0 { unsigned int nCount; Entry_14093F8C0** ppEntries; };
// 0x000000014093F8C0
void sub_000000014093F8C0(Stack_14093F8C0* pStack)
{
    if (!pStack->nCount)
        return;
    Entry_14093F8C0* pEntry = pStack->ppEntries[pStack->nCount - 1];
    if (pEntry->pEnd != 0)
    {
        pEntry->pEnd = 0;
        pEntry->pBegin = 0;
    }
    pEntry->n10 = g_0000000141D38140;
    pEntry->n14 = g_0000000141D38140;
    pEntry->n18 = g_0000000141D38140;
    pEntry->n28 = 0;
    pEntry->n30 = 0;
    pEntry->p38 = 0;
    pEntry->b36 = 0;
    pEntry->p40 = 0;
    pEntry->p48 = 0;
    Flags_14093F8C0* pFlags = &pEntry->tFlags;
    if (pFlags)
    {
        pFlags->bA = 0;
        pFlags->bB = 0;
        pFlags->nValue = 0;
    }
    pEntry->n50 = 0;
    pEntry->n54 = g_0000000141D38140;
    pEntry->n58 = g_0000000141D38140;
    --pStack->nCount;
}
