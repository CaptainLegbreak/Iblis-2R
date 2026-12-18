// Constructor: sets the vtable 0x1420BDE90, initialises the member at +0x08 (0x141234800) and zeroes +0x10..+0x1F.
// Written from the disassembly as a plain function.

#pragma pack(push, 4)
struct sub_0000000141B28210_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    int n10;                                         // +0x10
    unsigned long long n14;                          // +0x14
    int n1C;                                         // +0x1C
};
#pragma pack(pop)

extern const void* const g_00000001420BDE90;   // 0x00000001420BDE90
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x0000000141B28210
sub_0000000141B28210_Object* sub_0000000141B28210(sub_0000000141B28210_Object* pObject)
{
    pObject->pVtable = &g_00000001420BDE90;
    sub_0000000141234800(pObject->aMember);
    pObject->n14 = 0;
    pObject->n1C = 0;
    pObject->n10 = 0;
    return pObject;
}
