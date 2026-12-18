// Constructor: sets the vtable 0x14202A880, initialises the member at +0x08 (0x141234800) and zeroes the fields after it.
// Written from the disassembly as a plain function.

struct sub_000000014181E7E0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    unsigned long long n10;                          // +0x10
    unsigned long long n18;                          // +0x18
    int n20;                                         // +0x20
};

extern const void* const g_000000014202A880;   // 0x000000014202A880
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014181E7E0
sub_000000014181E7E0_Object* sub_000000014181E7E0(sub_000000014181E7E0_Object* pObject)
{
    pObject->pVtable = &g_000000014202A880;
    sub_0000000141234800(pObject->aMember);
    pObject->n10 = 0;
    pObject->n20 = 0;
    pObject->n18 = 0;
    return pObject;
}
