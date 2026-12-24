struct sub_00000001409E4DA0_Object
{
	char pad00[0x98];
	void* pTarget;   // +0x98
};

struct sub_00000001409E4DA0_Table;
struct sub_00000001409E4DA0_Item;
void sub_00000001409E4DA0(sub_00000001409E4DA0_Object* pObject, const sub_00000001409E4DA0_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_00000001409E4DA0_Item* const* ppItems);   // 0x00000001409E4DA0

// 0x00000001409D9960
void sub_00000001409D9960(sub_00000001409E4DA0_Object* pContext, int nA, int nB, int nC, int nD, void* pE)
{
	sub_00000001409E4DA0(pContext, (const sub_00000001409E4DA0_Table*)pContext->pTarget, nA, nB, nC, nD, (sub_00000001409E4DA0_Item*const*)pE);
}
