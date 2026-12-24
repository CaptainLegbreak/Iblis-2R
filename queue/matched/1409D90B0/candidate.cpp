struct sub_00000001409E5020_Object
{
	char pad00[0x90];
	void* pTarget;   // +0x90
};

struct sub_00000001409E5020_Table;
struct sub_00000001409E5020_Item;
void sub_00000001409E5020(sub_00000001409E5020_Object* pObject, const sub_00000001409E5020_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_00000001409E5020_Item* const* ppItems);   // 0x00000001409E5020

// 0x00000001409D90B0
void sub_00000001409D90B0(sub_00000001409E5020_Object* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_00000001409E5020(pContext, (const sub_00000001409E5020_Table*)pContext->pTarget, nA, nB, nC, nD, (sub_00000001409E5020_Item*const*)pE);
}
