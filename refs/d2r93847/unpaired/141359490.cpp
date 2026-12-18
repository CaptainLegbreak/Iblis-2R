// Constructor: sets the vtable 0x141FB5B50, initialises the member at +0x08 (0x141234800), then runs 0x14135A0E0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141359490_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FB5B50;   // 0x0000000141FB5B50
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014135A0E0(void* pObject);   // 0x000000014135A0E0

// 0x0000000141359490
sub_0000000141359490_Object* sub_0000000141359490(sub_0000000141359490_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB5B50;
    sub_0000000141234800(pObject->aMember);
    sub_000000014135A0E0(pObject);
    return pObject;
}
