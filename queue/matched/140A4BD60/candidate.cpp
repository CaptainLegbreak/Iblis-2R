struct Context_140A4BD60
{
	char pad00[0x90];
	void* pTarget;   // +0x90
};

void sub_0000000140A57C30(Context_140A4BD60* pContext, void* pTarget, int nA, int nB, int nC, int nD, void* pE);   // 0x0000000140A57C30

// 0x0000000140A4BD60
void sub_0000000140A4BD60(Context_140A4BD60* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57C30(pContext, pContext->pTarget, nA, nB, nC, nD, pE);
}
