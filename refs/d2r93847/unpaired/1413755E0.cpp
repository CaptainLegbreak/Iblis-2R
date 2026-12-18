// Constructor: sets the vtable 0x141FBA090, initialises the member at +0x08 (0x141234800), then runs 0x141375D90 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001413755E0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FBA090;   // 0x0000000141FBA090
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141375D90(void* pObject);   // 0x0000000141375D90

// 0x00000001413755E0
sub_00000001413755E0_Object* sub_00000001413755E0(sub_00000001413755E0_Object* pObject)
{
    pObject->pVtable = &g_0000000141FBA090;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141375D90(pObject);
    return pObject;
}
