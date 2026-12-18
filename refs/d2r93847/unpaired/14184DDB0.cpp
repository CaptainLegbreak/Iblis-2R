// Constructor: sets the vtable 0x1420305D8, initialises the member at +0x08 (0x141234800) and zeroes the fields after it.
// Written from the disassembly as a plain function.

struct sub_000000014184DDB0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    unsigned long long n10;                          // +0x10
    unsigned long long n18;                          // +0x18
    unsigned long long n20;                          // +0x20
};

extern const void* const g_00000001420305D8;   // 0x00000001420305D8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014184DDB0
sub_000000014184DDB0_Object* sub_000000014184DDB0(sub_000000014184DDB0_Object* pObject)
{
    pObject->pVtable = &g_00000001420305D8;
    sub_0000000141234800(pObject->aMember);
    pObject->n10 = 0;
    pObject->n18 = 0;
    pObject->n20 = 0;
    return pObject;
}
