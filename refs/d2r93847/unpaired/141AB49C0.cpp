// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x141AB1A80), then the final vtable 0x1420B12E0. Written from the disassembly as a plain
// function.

struct sub_0000000141AB49C0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_00000001420B12E0;   // 0x00000001420B12E0
void sub_0000000141AB1A80(void* pObject, void* pMember);   // 0x0000000141AB1A80

// 0x0000000141AB49C0
sub_0000000141AB49C0_Object* sub_0000000141AB49C0(sub_0000000141AB49C0_Object* pSource, sub_0000000141AB49C0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_0000000141AB1A80(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_00000001420B12E0;
    return pDest;
}
