// Constructor: sets the vtable 0x141FB5790, initialises the member at +0x08 (0x141234800), then runs 0x141358EB0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141357AC0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FB5790;   // 0x0000000141FB5790
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141358EB0(void* pObject);   // 0x0000000141358EB0

// 0x0000000141357AC0
sub_0000000141357AC0_Object* sub_0000000141357AC0(sub_0000000141357AC0_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB5790;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141358EB0(pObject);
    return pObject;
}
