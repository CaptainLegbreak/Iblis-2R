// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CBA1C0,
// copy-constructs the member at +0x08 (0x141013100), then the final vtable 0x141E2D608. Written from the disassembly as a plain
// function.

struct sub_00000001410226C0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CBA1C0;   // 0x0000000141CBA1C0
extern const void* const g_0000000141E2D608;   // 0x0000000141E2D608
void sub_0000000141013100(void* pObject, void* pMember);   // 0x0000000141013100

// 0x00000001410226C0
sub_00000001410226C0_Object* sub_00000001410226C0(sub_00000001410226C0_Object* pSource, sub_00000001410226C0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CBA1C0;
    sub_0000000141013100(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141E2D608;
    return pDest;
}
