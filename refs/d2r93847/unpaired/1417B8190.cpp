// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x14181E6F0), then the final vtable 0x1420201A0. Written from the disassembly as a plain
// function.

struct sub_00000001417B8190_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_00000001420201A0;   // 0x00000001420201A0
void sub_000000014181E6F0(void* pObject, void* pMember);   // 0x000000014181E6F0

// 0x00000001417B8190
sub_00000001417B8190_Object* sub_00000001417B8190(sub_00000001417B8190_Object* pSource, sub_00000001417B8190_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_000000014181E6F0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_00000001420201A0;
    return pDest;
}
