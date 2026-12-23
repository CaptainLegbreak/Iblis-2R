struct Writer_140A57C30
{
	char pad00[0x90];
	void* pTarget;   // +0x90
};

struct Source_140A57C30;
struct Item_140A57C30;
void sub_0000000140A57C30(Writer_140A57C30* pWriter, const Source_140A57C30* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_140A57C30* pItems);   // 0x0000000140A57C30

// 0x0000000140A4BD60
void sub_0000000140A4BD60(Writer_140A57C30* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57C30(pContext, (const Source_140A57C30*)pContext->pTarget, nA, nB, nC, nD, (const Item_140A57C30*)pE);
}
