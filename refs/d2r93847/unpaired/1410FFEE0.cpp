// Constructor: vtable 0x141D1BBB0, the 16-bit kind at +0x08 set to 2, then 0x141100BB0 with the argument and 0.
// Written from the disassembly as a plain function.

struct sub_00000001410FFEE0_Object
{
    const void* pVtable;                             // +0x00
    unsigned short nKind;                            // +0x08
};

extern const void* const g_0000000141D1BBB0;   // 0x0000000141D1BBB0
void sub_0000000141100BB0(sub_00000001410FFEE0_Object* pObject, void* pArg, void* pExtra);   // 0x0000000141100BB0

// 0x00000001410FFEE0
sub_00000001410FFEE0_Object* sub_00000001410FFEE0(sub_00000001410FFEE0_Object* pObject, void* pArg)
{
    pObject->pVtable = &g_0000000141D1BBB0;
    pObject->nKind = 2;
    sub_0000000141100BB0(pObject, pArg, nullptr);
    return pObject;
}
