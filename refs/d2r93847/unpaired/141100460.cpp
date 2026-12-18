// Constructor: sets the vtable 0x141D1BBB0 and the kind 2 (+0x08), then 0x141100E80(this, pArg, 0, -1). Written
// from the disassembly as a plain function.

struct sub_0000000141100460_Object
{
    const void* pVtable;                             // +0x00
    unsigned short nKind;                            // +0x08
};

extern const void* const g_0000000141D1BBB0;   // 0x0000000141D1BBB0
void sub_0000000141100E80(sub_0000000141100460_Object* pObject, void* pArg, int nZero, int nArg);   // 0x0000000141100E80

// 0x0000000141100460
sub_0000000141100460_Object* sub_0000000141100460(sub_0000000141100460_Object* pObject, void* pArg)
{
    pObject->pVtable = &g_0000000141D1BBB0;
    pObject->nKind = 2;
    sub_0000000141100E80(pObject, pArg, 0, -1);
    return pObject;
}
