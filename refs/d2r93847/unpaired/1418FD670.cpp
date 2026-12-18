// Constructor: sets the vtable 0x14204D7B8, initialises the member at +0x08 (0x141234800) and clears +0x10/+0x14.
// Written from the disassembly as a plain function.

#pragma pack(push, 4)
struct sub_00000001418FD670_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    int nCount;                                      // +0x10
    void* pData;                                     // +0x14
};
#pragma pack(pop)

extern const void* const g_000000014204D7B8;   // 0x000000014204D7B8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x00000001418FD670
sub_00000001418FD670_Object* sub_00000001418FD670(sub_00000001418FD670_Object* pObject)
{
    pObject->pVtable = &g_000000014204D7B8;
    sub_0000000141234800(pObject->aMember);
    pObject->pData = nullptr;
    pObject->nCount = 0;
    return pObject;
}
