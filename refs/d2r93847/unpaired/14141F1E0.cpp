// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x14141E220), then the final vtable 0x141FC8880. Written from the disassembly as a plain
// function.

struct sub_000000014141F1E0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000141FC8880;   // 0x0000000141FC8880
void sub_000000014141E220(void* pObject, void* pMember);   // 0x000000014141E220

// 0x000000014141F1E0
sub_000000014141F1E0_Object* sub_000000014141F1E0(sub_000000014141F1E0_Object* pSource, sub_000000014141F1E0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_000000014141E220(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141FC8880;
    return pDest;
}
