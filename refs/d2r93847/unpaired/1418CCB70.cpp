// Constructor: sets the vtable 0x1420452C8, initialises the member at +0x08 (0x141234800), then runs 0x14135C330 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001418CCB70_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_00000001420452C8;   // 0x00000001420452C8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014135C330(void* pObject);   // 0x000000014135C330

// 0x00000001418CCB70
sub_00000001418CCB70_Object* sub_00000001418CCB70(sub_00000001418CCB70_Object* pObject)
{
    pObject->pVtable = &g_00000001420452C8;
    sub_0000000141234800(pObject->aMember);
    sub_000000014135C330(pObject);
    return pObject;
}
