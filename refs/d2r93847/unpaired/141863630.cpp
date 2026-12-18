// Constructor: sets the vtable 0x142034800, initialises the member at +0x08 (0x141234800), then runs 0x14184D2C0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141863630_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000142034800;   // 0x0000000142034800
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014184D2C0(void* pObject);   // 0x000000014184D2C0

// 0x0000000141863630
sub_0000000141863630_Object* sub_0000000141863630(sub_0000000141863630_Object* pObject)
{
    pObject->pVtable = &g_0000000142034800;
    sub_0000000141234800(pObject->aMember);
    sub_000000014184D2C0(pObject);
    return pObject;
}
