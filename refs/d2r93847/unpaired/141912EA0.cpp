// Constructor: sets the vtable 0x1420509F8, initialises the member at +0x08 (0x141234800) and clears the pointers at
// +0x10 and +0x18. Written from the disassembly as a plain function.

struct sub_0000000141912EA0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    void* pData;                                     // +0x10
    void* pData18;                                   // +0x18
};

extern const void* const g_00000001420509F8;   // 0x00000001420509F8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x0000000141912EA0
sub_0000000141912EA0_Object* sub_0000000141912EA0(sub_0000000141912EA0_Object* pObject)
{
    pObject->pVtable = &g_00000001420509F8;
    sub_0000000141234800(pObject->aMember);
    pObject->pData = nullptr;
    pObject->pData18 = nullptr;
    return pObject;
}
