// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x141AB19F0), then the final vtable 0x1420B13D0. Written from the disassembly as a plain
// function.

struct sub_0000000141AB48F0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_00000001420B13D0;   // 0x00000001420B13D0
void sub_0000000141AB19F0(void* pObject, void* pMember);   // 0x0000000141AB19F0

// 0x0000000141AB48F0
sub_0000000141AB48F0_Object* sub_0000000141AB48F0(sub_0000000141AB48F0_Object* pSource, sub_0000000141AB48F0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_0000000141AB19F0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_00000001420B13D0;
    return pDest;
}
