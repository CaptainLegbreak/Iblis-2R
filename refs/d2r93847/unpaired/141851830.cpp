// Constructor: sets the vtable 0x142030F80, initialises the member at +0x08 (0x141234800), then runs 0x141855CB0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141851830_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000142030F80;   // 0x0000000142030F80
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141855CB0(void* pObject);   // 0x0000000141855CB0

// 0x0000000141851830
sub_0000000141851830_Object* sub_0000000141851830(sub_0000000141851830_Object* pObject)
{
    pObject->pVtable = &g_0000000142030F80;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141855CB0(pObject);
    return pObject;
}
