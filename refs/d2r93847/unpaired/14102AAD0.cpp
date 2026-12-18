// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CBA1C0,
// copy-constructs the member at +0x08 (0x141013100), then the final vtable 0x141E2E260. Written from the disassembly as a plain
// function.

struct sub_000000014102AAD0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CBA1C0;   // 0x0000000141CBA1C0
extern const void* const g_0000000141E2E260;   // 0x0000000141E2E260
void sub_0000000141013100(void* pObject, void* pMember);   // 0x0000000141013100

// 0x000000014102AAD0
sub_000000014102AAD0_Object* sub_000000014102AAD0(sub_000000014102AAD0_Object* pSource, sub_000000014102AAD0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CBA1C0;
    sub_0000000141013100(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141E2E260;
    return pDest;
}
