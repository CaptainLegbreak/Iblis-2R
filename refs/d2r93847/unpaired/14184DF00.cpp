// Constructor: sets the vtable 0x1420304A8, initialises the member at +0x08 (0x141234800) and zeroes the fields after it.
// Written from the disassembly as a plain function.

#pragma pack(push, 4)
struct sub_000000014184DF00_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    int n10;                                         // +0x10
    unsigned long long n14;                          // +0x14
    unsigned long long n1C;                          // +0x1C
};
#pragma pack(pop)

extern const void* const g_00000001420304A8;   // 0x00000001420304A8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014184DF00
sub_000000014184DF00_Object* sub_000000014184DF00(sub_000000014184DF00_Object* pObject)
{
    pObject->pVtable = &g_00000001420304A8;
    sub_0000000141234800(pObject->aMember);
    pObject->n14 = 0;
    pObject->n1C = 0;
    pObject->n10 = 0;
    return pObject;
}
