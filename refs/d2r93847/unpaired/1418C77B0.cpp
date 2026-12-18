// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x1418C6910), then the final vtable 0x142045160. Written from the disassembly as a plain
// function.

struct sub_00000001418C77B0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000142045160;   // 0x0000000142045160
void sub_00000001418C6910(void* pObject, void* pMember);   // 0x00000001418C6910

// 0x00000001418C77B0
sub_00000001418C77B0_Object* sub_00000001418C77B0(sub_00000001418C77B0_Object* pSource, sub_00000001418C77B0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_00000001418C6910(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000142045160;
    return pDest;
}
