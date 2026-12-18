// Constructor: sets the vtable 0x14203A178, initialises the member at +0x08 (0x141234800) and clears the pointers at
// +0x10 and +0x18. Written from the disassembly as a plain function.

struct sub_000000014187E800_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
    void* pData;                                     // +0x10
    void* pData18;                                   // +0x18
};

extern const void* const g_000000014203A178;   // 0x000000014203A178
void sub_0000000141234800(void* pMember);   // 0x0000000141234800

// 0x000000014187E800
sub_000000014187E800_Object* sub_000000014187E800(sub_000000014187E800_Object* pObject)
{
    pObject->pVtable = &g_000000014203A178;
    sub_0000000141234800(pObject->aMember);
    pObject->pData = nullptr;
    pObject->pData18 = nullptr;
    return pObject;
}
