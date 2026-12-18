// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x140FD04F0), then the final vtable 0x141E210C8. Written from the disassembly as a plain
// function.

struct sub_0000000140FD0D50_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000141E210C8;   // 0x0000000141E210C8
void sub_0000000140FD04F0(void* pObject, void* pMember);   // 0x0000000140FD04F0

// 0x0000000140FD0D50
sub_0000000140FD0D50_Object* sub_0000000140FD0D50(sub_0000000140FD0D50_Object* pSource, sub_0000000140FD0D50_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_0000000140FD04F0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141E210C8;
    return pDest;
}
