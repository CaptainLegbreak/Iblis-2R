// Constructor: sets the vtable 0x14204D260, initialises the member at +0x08 (0x141234800), then runs 0x141855CB0 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001418FD5A0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014204D260;   // 0x000000014204D260
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141855CB0(void* pObject);   // 0x0000000141855CB0

// 0x00000001418FD5A0
sub_00000001418FD5A0_Object* sub_00000001418FD5A0(sub_00000001418FD5A0_Object* pObject)
{
    pObject->pVtable = &g_000000014204D260;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141855CB0(pObject);
    return pObject;
}
