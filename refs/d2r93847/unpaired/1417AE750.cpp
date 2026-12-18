// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141E32768,
// copy-constructs the member at +0x08 (0x140E74CA0), then the final vtable 0x14201F660. Written from the disassembly as a plain
// function.

struct sub_00000001417AE750_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141E32768;   // 0x0000000141E32768
extern const void* const g_000000014201F660;   // 0x000000014201F660
void sub_0000000140E74CA0(void* pObject, void* pMember);   // 0x0000000140E74CA0

// 0x00000001417AE750
sub_00000001417AE750_Object* sub_00000001417AE750(sub_00000001417AE750_Object* pSource, sub_00000001417AE750_Object* pDest)
{
    pDest->pVtable = &g_0000000141E32768;
    sub_0000000140E74CA0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_000000014201F660;
    return pDest;
}
