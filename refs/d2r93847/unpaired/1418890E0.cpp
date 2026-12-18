// Constructor: sets the vtable 0x14203C3A8, initialises the member at +0x08 (0x141234800), then runs 0x14188FAF0 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001418890E0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014203C3A8;   // 0x000000014203C3A8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014188FAF0(void* pObject);   // 0x000000014188FAF0

// 0x00000001418890E0
sub_00000001418890E0_Object* sub_00000001418890E0(sub_00000001418890E0_Object* pObject)
{
    pObject->pVtable = &g_000000014203C3A8;
    sub_0000000141234800(pObject->aMember);
    sub_000000014188FAF0(pObject);
    return pObject;
}
