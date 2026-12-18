// Constructor: sets the vtable 0x14204C6A0, initialises the member at +0x08 (0x141234800) and zeroes +0x10..+0x1F.
// Written from the disassembly as a plain function.

#pragma pack(push, 4)
struct sub_00000001418F6F70_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    int n10;                                         // +0x10
    unsigned long long n14;                          // +0x14
    int n1C;                                         // +0x1C
};
#pragma pack(pop)

extern const void* const g_000000014204C6A0;   // 0x000000014204C6A0
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x00000001418F6F70
sub_00000001418F6F70_Object* sub_00000001418F6F70(sub_00000001418F6F70_Object* pObject)
{
    pObject->pVtable = &g_000000014204C6A0;
    sub_0000000141234800(pObject->aMember);
    pObject->n14 = 0;
    pObject->n1C = 0;
    pObject->n10 = 0;
    return pObject;
}
