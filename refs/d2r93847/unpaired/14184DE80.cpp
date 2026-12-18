// Constructor: sets the vtable 0x142030670, initialises the member at +0x08 (0x141234800) and zeroes the fields after it.
// Written from the disassembly as a plain function.

struct sub_000000014184DE80_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    unsigned long long n10;                          // +0x10
    unsigned long long n18;                          // +0x18
    int n20;                                         // +0x20
};

extern const void* const g_0000000142030670;   // 0x0000000142030670
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014184DE80
sub_000000014184DE80_Object* sub_000000014184DE80(sub_000000014184DE80_Object* pObject)
{
    pObject->pVtable = &g_0000000142030670;
    sub_0000000141234800(pObject->aMember);
    pObject->n10 = 0;
    pObject->n18 = 0;
    pObject->n20 = 0;
    return pObject;
}
