// Constructor: sets the vtable 0x142032058, initialises the member at +0x08 (0x141234800), then runs 0x141834BD0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141857000_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000142032058;   // 0x0000000142032058
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141834BD0(void* pObject);   // 0x0000000141834BD0

// 0x0000000141857000
sub_0000000141857000_Object* sub_0000000141857000(sub_0000000141857000_Object* pObject)
{
    pObject->pVtable = &g_0000000142032058;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141834BD0(pObject);
    return pObject;
}
