struct Context_0000000140A4C710
{
    char aPad000[0x98];
    void* p98;                              // +0x98
};

void sub_0000000140A57D10(Context_0000000140A4C710* pContext, void* p98, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth);   // 0x0000000140A57D10

// 0x0000000140A4C710
void sub_0000000140A4C710(Context_0000000140A4C710* pContext, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth)
{
    sub_0000000140A57D10(pContext, pContext->p98, nFirst, nSecond, nThird, nFourth, pFifth);
}
