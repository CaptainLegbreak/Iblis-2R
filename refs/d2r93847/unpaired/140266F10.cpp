// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141E32768,
// copy-constructs the member at +0x08 (0x140265F10), then the final vtable 0x141CE9B58. Written from the disassembly as a plain
// function.

struct sub_0000000140266F10_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141E32768;   // 0x0000000141E32768
extern const void* const g_0000000141CE9B58;   // 0x0000000141CE9B58
void sub_0000000140265F10(void* pObject, void* pMember);   // 0x0000000140265F10

// 0x0000000140266F10
sub_0000000140266F10_Object* sub_0000000140266F10(sub_0000000140266F10_Object* pSource, sub_0000000140266F10_Object* pDest)
{
    pDest->pVtable = &g_0000000141E32768;
    sub_0000000140265F10(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141CE9B58;
    return pDest;
}
