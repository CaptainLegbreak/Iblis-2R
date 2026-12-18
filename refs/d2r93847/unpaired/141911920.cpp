// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x1419113C0), then the final vtable 0x1420508D8. Written from the disassembly as a plain
// function.

struct sub_0000000141911920_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_00000001420508D8;   // 0x00000001420508D8
void sub_00000001419113C0(void* pObject, void* pMember);   // 0x00000001419113C0

// 0x0000000141911920
sub_0000000141911920_Object* sub_0000000141911920(sub_0000000141911920_Object* pSource, sub_0000000141911920_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_00000001419113C0(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_00000001420508D8;
    return pDest;
}
