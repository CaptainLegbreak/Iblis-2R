// Constructor: sets the vtable 0x14203D920, initialises the member at +0x08 (0x141234800), then runs 0x14136BA40 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001418910B0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014203D920;   // 0x000000014203D920
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014136BA40(void* pObject);   // 0x000000014136BA40

// 0x00000001418910B0
sub_00000001418910B0_Object* sub_00000001418910B0(sub_00000001418910B0_Object* pObject)
{
    pObject->pVtable = &g_000000014203D920;
    sub_0000000141234800(pObject->aMember);
    sub_000000014136BA40(pObject);
    return pObject;
}
