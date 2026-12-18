// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x1418A6F10), then the final vtable 0x14201B4F0. Written from the disassembly as a plain
// function.

struct sub_0000000141775570_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_000000014201B4F0;   // 0x000000014201B4F0
void sub_00000001418A6F10(void* pObject, void* pMember);   // 0x00000001418A6F10

// 0x0000000141775570
sub_0000000141775570_Object* sub_0000000141775570(sub_0000000141775570_Object* pSource, sub_0000000141775570_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_00000001418A6F10(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_000000014201B4F0;
    return pDest;
}
