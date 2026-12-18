// Constructor: sets the vtable 0x14204A980, initialises the member at +0x08 (0x141234800) and clears the pointer at
// +0x10. Written from the disassembly as a plain function.

struct sub_00000001418ECFD0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    void* pData;                                     // +0x10
};

extern const void* const g_000000014204A980;   // 0x000000014204A980
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x00000001418ECFD0
sub_00000001418ECFD0_Object* sub_00000001418ECFD0(sub_00000001418ECFD0_Object* pObject)
{
    pObject->pVtable = &g_000000014204A980;
    sub_0000000141234800(pObject->aMember);
    pObject->pData = nullptr;
    return pObject;
}
