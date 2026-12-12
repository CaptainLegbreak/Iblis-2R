struct Context_140A4BDA0
{
	char pad00[0x90];
	void* pTarget;   // +0x90
};

void sub_0000000140A57D10(Context_140A4BDA0* pContext, void* pTarget, int nA, int nB, int nC, int nD, void* pE);   // 0x0000000140A57D10

// 0x0000000140A4BDA0
void sub_0000000140A4BDA0(Context_140A4BDA0* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57D10(pContext, pContext->pTarget, nA, nB, nC, nD, pE);
}
