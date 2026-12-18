// Constructor: sets the vtable 0x14204C7D0, initialises the member at +0x08 (0x141234800) and clears the pointer at
// +0x10. Written from the disassembly as a plain function.

struct sub_00000001418F6F40_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    void* pData;                                     // +0x10
};

extern const void* const g_000000014204C7D0;   // 0x000000014204C7D0
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x00000001418F6F40
sub_00000001418F6F40_Object* sub_00000001418F6F40(sub_00000001418F6F40_Object* pObject)
{
    pObject->pVtable = &g_000000014204C7D0;
    sub_0000000141234800(pObject->aMember);
    pObject->pData = nullptr;
    return pObject;
}
