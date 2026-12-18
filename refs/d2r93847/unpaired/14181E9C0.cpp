// Constructor: sets the vtable 0x14202ACA8, initialises the member at +0x08 (0x141234800) and zeroes the fields after it.
// Written from the disassembly as a plain function.

#pragma pack(push, 4)
struct sub_000000014181E9C0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    int n10;                                         // +0x10
    unsigned long long n14;                          // +0x14
    unsigned long long n1C;                          // +0x1C
    int n24;                                         // +0x24
};
#pragma pack(pop)

extern const void* const g_000000014202ACA8;   // 0x000000014202ACA8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014181E9C0
sub_000000014181E9C0_Object* sub_000000014181E9C0(sub_000000014181E9C0_Object* pObject)
{
    pObject->pVtable = &g_000000014202ACA8;
    sub_0000000141234800(pObject->aMember);
    pObject->n14 = 0;
    pObject->n1C = 0;
    pObject->n24 = 0;
    pObject->n10 = 0;
    return pObject;
}
