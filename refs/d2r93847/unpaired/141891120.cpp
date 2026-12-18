// Constructor: sets the vtable 0x14203D460, initialises the member at +0x08 (0x141234800), then runs 0x141895440 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141891120_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014203D460;   // 0x000000014203D460
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141895440(void* pObject);   // 0x0000000141895440

// 0x0000000141891120
sub_0000000141891120_Object* sub_0000000141891120(sub_0000000141891120_Object* pObject)
{
    pObject->pVtable = &g_000000014203D460;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141895440(pObject);
    return pObject;
}
