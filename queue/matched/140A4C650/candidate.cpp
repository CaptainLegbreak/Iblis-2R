struct sub_0000000140A57A90_Object
{
	char pad00[0x98];
	void* pTarget;   // +0x98
};

struct sub_0000000140A57A90_Table;
struct sub_0000000140A57A90_Item;
void sub_0000000140A57A90(sub_0000000140A57A90_Object* pObject, const sub_0000000140A57A90_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_0000000140A57A90_Item* const* ppItems);   // 0x0000000140A57A90

// 0x0000000140A4C650
void sub_0000000140A4C650(sub_0000000140A57A90_Object* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57A90(pContext, (const sub_0000000140A57A90_Table*)pContext->pTarget, nA, nB, nC, nD, (sub_0000000140A57A90_Item*const*)pE);
}
