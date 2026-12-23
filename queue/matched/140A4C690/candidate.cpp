struct Writer_140A57B50
{
    char aPad000[0x98];
    void* p98;                              // +0x98
};

struct Source_140A57B50;
struct Item_140A57B50;
void sub_0000000140A57B50(Writer_140A57B50* pWriter, const Source_140A57B50* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_140A57B50* const* ppItems);   // 0x0000000140A57B50

// 0x0000000140A4C690
void sub_0000000140A4C690(Writer_140A57B50* pContext, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth)
{
    sub_0000000140A57B50(pContext, (const Source_140A57B50*)pContext->p98, nFirst, nSecond, nThird, nFourth, (const Item_140A57B50*const*)pFifth);
}
