// Constructor: sets the vtable 0x142031FC0, initialises the member at +0x08 (0x141234800), then runs 0x141860150 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141856FD0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000142031FC0;   // 0x0000000142031FC0
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141860150(void* pObject);   // 0x0000000141860150

// 0x0000000141856FD0
sub_0000000141856FD0_Object* sub_0000000141856FD0(sub_0000000141856FD0_Object* pObject)
{
    pObject->pVtable = &g_0000000142031FC0;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141860150(pObject);
    return pObject;
}
