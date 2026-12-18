// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x14181EA00), then the final vtable 0x14201B5E0. Written from the disassembly as a plain
// function.

struct sub_0000000141775700_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_000000014201B5E0;   // 0x000000014201B5E0
void sub_000000014181EA00(void* pObject, void* pMember);   // 0x000000014181EA00

// 0x0000000141775700
sub_0000000141775700_Object* sub_0000000141775700(sub_0000000141775700_Object* pSource, sub_0000000141775700_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_000000014181EA00(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_000000014201B5E0;
    return pDest;
}
