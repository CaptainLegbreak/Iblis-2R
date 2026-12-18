// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CBA1C0,
// copy-constructs the member at +0x08 (0x14069A810), then the final vtable 0x141D50120. Written from the disassembly as a plain
// function.

struct sub_00000001406AB790_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CBA1C0;   // 0x0000000141CBA1C0
extern const void* const g_0000000141D50120;   // 0x0000000141D50120
void sub_000000014069A810(void* pObject, void* pMember);   // 0x000000014069A810

// 0x00000001406AB790
sub_00000001406AB790_Object* sub_00000001406AB790(sub_00000001406AB790_Object* pSource, sub_00000001406AB790_Object* pDest)
{
    pDest->pVtable = &g_0000000141CBA1C0;
    sub_000000014069A810(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141D50120;
    return pDest;
}
