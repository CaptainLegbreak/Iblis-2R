struct Writer_1409E4F40
{
	char pad00[0x90];
	void* pTarget;   // +0x90
};

struct Source_1409E4F40;
struct Item_1409E4F40;
void sub_00000001409E4F40(Writer_1409E4F40* pWriter, const Source_1409E4F40* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_1409E4F40* pItems);   // 0x00000001409E4F40

// 0x00000001409D9070
void sub_00000001409D9070(Writer_1409E4F40* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_00000001409E4F40(pContext, (const Source_1409E4F40*)pContext->pTarget, nA, nB, nC, nD, (const Item_1409E4F40*)pE);
}
