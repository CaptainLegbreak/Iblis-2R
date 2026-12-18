// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x140722ED0), then the final vtable 0x141DFDA48. Written from the disassembly as a plain
// function.

struct sub_0000000140E66D80_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000141DFDA48;   // 0x0000000141DFDA48
void sub_0000000140722ED0(void* pObject, void* pMember);   // 0x0000000140722ED0

// 0x0000000140E66D80
sub_0000000140E66D80_Object* sub_0000000140E66D80(sub_0000000140E66D80_Object* pSource, sub_0000000140E66D80_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_0000000140722ED0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141DFDA48;
    return pDest;
}
