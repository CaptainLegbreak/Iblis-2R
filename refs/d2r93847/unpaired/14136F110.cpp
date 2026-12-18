// Constructor: sets the vtable 0x141FB9020, initialises the member at +0x08 (0x141234800) and zeroes the fields after it.
// Written from the disassembly as a plain function.

#pragma pack(push, 4)
struct sub_000000014136F110_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    int n10;                                         // +0x10
    unsigned long long n14;                          // +0x14
    unsigned short n1C;                              // +0x1C
    char _unk0x1E[0x2];
    int n20;                                         // +0x20
};
#pragma pack(pop)

extern const void* const g_0000000141FB9020;   // 0x0000000141FB9020
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014136F110
sub_000000014136F110_Object* sub_000000014136F110(sub_000000014136F110_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB9020;
    sub_0000000141234800(pObject->aMember);
    pObject->n14 = 0;
    pObject->n1C = 0;
    pObject->n20 = 0;
    pObject->n10 = 0;
    return pObject;
}
