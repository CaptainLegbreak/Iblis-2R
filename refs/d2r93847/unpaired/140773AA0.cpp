// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CBA1C0,
// copy-constructs the member at +0x08 (0x140722C60), then the final vtable 0x141D58B88. Written from the disassembly as a plain
// function.

struct sub_0000000140773AA0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CBA1C0;   // 0x0000000141CBA1C0
extern const void* const g_0000000141D58B88;   // 0x0000000141D58B88
void sub_0000000140722C60(void* pObject, void* pMember);   // 0x0000000140722C60

// 0x0000000140773AA0
sub_0000000140773AA0_Object* sub_0000000140773AA0(sub_0000000140773AA0_Object* pSource, sub_0000000140773AA0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CBA1C0;
    sub_0000000140722C60(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141D58B88;
    return pDest;
}
