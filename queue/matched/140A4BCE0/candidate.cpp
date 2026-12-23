struct Unit_A4BCE0
{
    char pad0[0x90];
    void* p90;
};

struct sub_0000000140A57A90_Object;
struct sub_0000000140A57A90_Table;
struct sub_0000000140A57A90_Item;
void sub_0000000140A57A90(sub_0000000140A57A90_Object* pObject, const sub_0000000140A57A90_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_0000000140A57A90_Item* const* ppItems);   // 0x0000000140A57A90

// 0x0000000140A4BCE0
void sub_0000000140A4BCE0(Unit_A4BCE0* pThis, int a, int b, int c, int d, void* e)
{
    sub_0000000140A57A90((sub_0000000140A57A90_Object*)pThis, (const sub_0000000140A57A90_Table*)pThis->p90, a, b, c, d, (sub_0000000140A57A90_Item*const*)e);
}
