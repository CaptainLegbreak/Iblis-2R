struct Writer_140A57C30
{
    char aPad000[0x98];
    void* p98;                              // +0x98
};

struct Source_140A57C30;
struct Item_140A57C30;
void sub_0000000140A57C30(Writer_140A57C30* pWriter, const Source_140A57C30* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_140A57C30* pItems);   // 0x0000000140A57C30

// 0x0000000140A4C6D0
void sub_0000000140A4C6D0(Writer_140A57C30* pContext, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth)
{
    sub_0000000140A57C30(pContext, (const Source_140A57C30*)pContext->p98, nFirst, nSecond, nThird, nFourth, (const Item_140A57C30*)pFifth);
}
