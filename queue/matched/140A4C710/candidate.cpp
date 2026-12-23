struct sub_0000000140A57D10_Object
{
    char aPad000[0x98];
    void* p98;                              // +0x98
};

struct sub_0000000140A57D10_Table;
struct sub_0000000140A57D10_Item;
void sub_0000000140A57D10(sub_0000000140A57D10_Object* pObject, const sub_0000000140A57D10_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_0000000140A57D10_Item* const* ppItems);   // 0x0000000140A57D10

// 0x0000000140A4C710
void sub_0000000140A4C710(sub_0000000140A57D10_Object* pContext, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth)
{
    sub_0000000140A57D10(pContext, (const sub_0000000140A57D10_Table*)pContext->p98, nFirst, nSecond, nThird, nFourth, (sub_0000000140A57D10_Item*const*)pFifth);
}
