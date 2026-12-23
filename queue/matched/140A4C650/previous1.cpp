struct Context_140A4C650
{
	char pad00[0x98];
	void* pTarget;   // +0x98
};

void sub_0000000140A57A90(Context_140A4C650* pContext, void* pTarget, int nA, int nB, int nC, int nD, void* pE);   // 0x0000000140A57A90

// 0x0000000140A4C650
void sub_0000000140A4C650(Context_140A4C650* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57A90(pContext, pContext->pTarget, nA, nB, nC, nD, pE);
}
