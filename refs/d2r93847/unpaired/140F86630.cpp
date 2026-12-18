// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x1402918C0), then the final vtable 0x141E194E0. Written from the disassembly as a plain
// function.

struct sub_0000000140F86630_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000141E194E0;   // 0x0000000141E194E0
void sub_00000001402918C0(void* pObject, void* pMember);   // 0x00000001402918C0

// 0x0000000140F86630
sub_0000000140F86630_Object* sub_0000000140F86630(sub_0000000140F86630_Object* pSource, sub_0000000140F86630_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_00000001402918C0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141E194E0;
    return pDest;
}
