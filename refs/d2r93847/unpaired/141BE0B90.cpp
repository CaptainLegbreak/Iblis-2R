// Virtual-base thunk: from the subobject at +0xB0 back to the object, through its vbtable to the virtual base,
// calls the base's slot 3 and passes the result on to 0x141C03DC0. Written from the disassembly.

struct sub_0000000141BE0B90_Base;

struct sub_0000000141BE0B90_BaseVTable
{
    void* aUnknown[3];
    void* (*pfGet)(sub_0000000141BE0B90_Base* pThis);   // +0x18
};

struct sub_0000000141BE0B90_Base
{
    const sub_0000000141BE0B90_BaseVTable* pVTable;
};

void sub_0000000141C03DC0(void* pValue);   // 0x0000000141C03DC0

// 0x0000000141BE0B90
void sub_0000000141BE0B90(char* pThis)
{
    const int nOffset = (*reinterpret_cast<int* const*>(pThis - 0xB0))[1];
    sub_0000000141BE0B90_Base* pBase = reinterpret_cast<sub_0000000141BE0B90_Base*>(pThis - 0xB0 + nOffset);
    sub_0000000141C03DC0(pBase->pVTable->pfGet(pBase));
}
