struct sub_00000001409E5020_Object
{
    char aPad000[0x98];
    void* p98;                              // +0x98
};

struct sub_00000001409E5020_Table;
struct sub_00000001409E5020_Item;
void sub_00000001409E5020(sub_00000001409E5020_Object* pObject, const sub_00000001409E5020_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_00000001409E5020_Item* const* ppItems);   // 0x00000001409E5020

// 0x00000001409D9A20
void sub_00000001409D9A20(sub_00000001409E5020_Object* pContext, int nFirst, int nSecond, int nThird, int nFourth, void* pFifth)
{
    sub_00000001409E5020(pContext, (const sub_00000001409E5020_Table*)pContext->p98, nFirst, nSecond, nThird, nFourth, (sub_00000001409E5020_Item*const*)pFifth);
}
