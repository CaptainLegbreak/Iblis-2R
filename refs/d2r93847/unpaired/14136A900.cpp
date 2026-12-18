// Constructor: sets the vtable 0x141FB8478, initialises the member at +0x08 (0x141234800) and zeroes the fields after it.
// Written from the disassembly as a plain function.

#pragma pack(push, 4)
struct sub_000000014136A900_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    unsigned long long n10;                          // +0x10
    unsigned short n18;                              // +0x18
    char _unk0x1A[0x2];
    unsigned long long n1C;                          // +0x1C
};
#pragma pack(pop)

extern const void* const g_0000000141FB8478;   // 0x0000000141FB8478
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014136A900
sub_000000014136A900_Object* sub_000000014136A900(sub_000000014136A900_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB8478;
    sub_0000000141234800(pObject->aMember);
    pObject->n10 = 0;
    pObject->n18 = 0;
    pObject->n1C = 0;
    return pObject;
}
