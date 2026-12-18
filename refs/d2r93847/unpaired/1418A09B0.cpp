// Constructor: sets the vtable 0x14203FAD0, initialises the member at +0x08 (0x141234800), then runs 0x1418A2110 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001418A09B0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014203FAD0;   // 0x000000014203FAD0
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_00000001418A2110(void* pObject);   // 0x00000001418A2110

// 0x00000001418A09B0
sub_00000001418A09B0_Object* sub_00000001418A09B0(sub_00000001418A09B0_Object* pObject)
{
    pObject->pVtable = &g_000000014203FAD0;
    sub_0000000141234800(pObject->aMember);
    sub_00000001418A2110(pObject);
    return pObject;
}
