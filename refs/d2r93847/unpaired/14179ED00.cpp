// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x140E74CA0), then the final vtable 0x14201E8F0. Written from the disassembly as a plain
// function.

struct sub_000000014179ED00_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_000000014201E8F0;   // 0x000000014201E8F0
void sub_0000000140E74CA0(void* pObject, void* pMember);   // 0x0000000140E74CA0

// 0x000000014179ED00
sub_000000014179ED00_Object* sub_000000014179ED00(sub_000000014179ED00_Object* pSource, sub_000000014179ED00_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_0000000140E74CA0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_000000014201E8F0;
    return pDest;
}
