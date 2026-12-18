// Constructor: sets the vtable 0x14202AA48, initialises the member at +0x08 (0x141234800) and zeroes the fields after it.
// Written from the disassembly as a plain function.

struct sub_000000014181EC40_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    unsigned long long n10;                          // +0x10
    unsigned long long n18;                          // +0x18
    unsigned long long n20;                          // +0x20
};

extern const void* const g_000000014202AA48;   // 0x000000014202AA48
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014181EC40
sub_000000014181EC40_Object* sub_000000014181EC40(sub_000000014181EC40_Object* pObject)
{
    pObject->pVtable = &g_000000014202AA48;
    sub_0000000141234800(pObject->aMember);
    pObject->n10 = 0;
    pObject->n18 = 0;
    pObject->n20 = 0;
    return pObject;
}
