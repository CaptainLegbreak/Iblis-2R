// Constructor: vtable 0x141DC5BC0, the owner at +0x08, the member at +0x10 (0x140B6AEC0) and a cleared flag at
// +0x60. Written from the disassembly as a plain function.

struct sub_0000000140B80F90_Object
{
    const void* pVtable;                             // +0x00
    void* pOwner;                                    // +0x08
    unsigned char aMember[0x50];                     // +0x10
    bool bFlag;                                      // +0x60
};

extern const void* const g_0000000141DC5BC0;   // 0x0000000141DC5BC0
void sub_0000000140B6AEC0(void* pMember);   // 0x0000000140B6AEC0

// 0x0000000140B80F90
sub_0000000140B80F90_Object* sub_0000000140B80F90(sub_0000000140B80F90_Object* pObject, void* pOwner)
{
    pObject->pOwner = pOwner;
    pObject->pVtable = &g_0000000141DC5BC0;
    sub_0000000140B6AEC0(pObject->aMember);
    pObject->bFlag = false;
    return pObject;
}
