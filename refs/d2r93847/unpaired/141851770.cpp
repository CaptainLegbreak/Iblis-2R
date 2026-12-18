// Constructor: sets the vtable 0x1420310B0, initialises the member at +0x08 (0x141234800), then runs 0x141358EB0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141851770_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_00000001420310B0;   // 0x00000001420310B0
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141358EB0(void* pObject);   // 0x0000000141358EB0

// 0x0000000141851770
sub_0000000141851770_Object* sub_0000000141851770(sub_0000000141851770_Object* pObject)
{
    pObject->pVtable = &g_00000001420310B0;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141358EB0(pObject);
    return pObject;
}
