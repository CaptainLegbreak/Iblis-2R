struct Context_0000000140A4C6D0
{
    char aPad000[0x98];
    void* p98;                              // +0x98
};

void sub_0000000140A57C30(Context_0000000140A4C6D0* pContext, void* p98, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth);   // 0x0000000140A57C30

// 0x0000000140A4C6D0
void sub_0000000140A4C6D0(Context_0000000140A4C6D0* pContext, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth)
{
    sub_0000000140A57C30(pContext, pContext->p98, nFirst, nSecond, nThird, nFourth, pFifth);
}
