struct Unit_A4BCE0
{
    char pad0[0x90];
    void* p90;
};

struct sub_00000001409E4DA0_Object;
struct sub_00000001409E4DA0_Table;
struct sub_00000001409E4DA0_Item;
void sub_00000001409E4DA0(sub_00000001409E4DA0_Object* pObject, const sub_00000001409E4DA0_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_00000001409E4DA0_Item* const* ppItems);   // 0x00000001409E4DA0

// 0x00000001409D8FF0
void sub_00000001409D8FF0(Unit_A4BCE0* pThis, int a, int b, int c, int d, void* e)
{
    sub_00000001409E4DA0((sub_00000001409E4DA0_Object*)pThis, (const sub_00000001409E4DA0_Table*)pThis->p90, a, b, c, d, (sub_00000001409E4DA0_Item*const*)e);
}
