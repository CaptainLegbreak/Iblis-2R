// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CBA1C0,
// copy-constructs the member at +0x08 (0x140722AC0), then the final vtable 0x141D58B40. Written from the disassembly as a plain
// function.

struct sub_0000000140773940_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CBA1C0;   // 0x0000000141CBA1C0
extern const void* const g_0000000141D58B40;   // 0x0000000141D58B40
void sub_0000000140722AC0(void* pObject, void* pMember);   // 0x0000000140722AC0

// 0x0000000140773940
sub_0000000140773940_Object* sub_0000000140773940(sub_0000000140773940_Object* pSource, sub_0000000140773940_Object* pDest)
{
    pDest->pVtable = &g_0000000141CBA1C0;
    sub_0000000140722AC0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141D58B40;
    return pDest;
}
