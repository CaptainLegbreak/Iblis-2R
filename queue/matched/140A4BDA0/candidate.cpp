struct sub_0000000140A57D10_Object
{
	char pad00[0x90];
	void* pTarget;   // +0x90
};

struct sub_0000000140A57D10_Table;
struct sub_0000000140A57D10_Item;
void sub_0000000140A57D10(sub_0000000140A57D10_Object* pObject, const sub_0000000140A57D10_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_0000000140A57D10_Item* const* ppItems);   // 0x0000000140A57D10

// 0x0000000140A4BDA0
void sub_0000000140A4BDA0(sub_0000000140A57D10_Object* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57D10(pContext, (const sub_0000000140A57D10_Table*)pContext->pTarget, nA, nB, nC, nD, (sub_0000000140A57D10_Item*const*)pE);
}
