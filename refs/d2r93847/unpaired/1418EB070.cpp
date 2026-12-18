// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x1418E9E70), then the final vtable 0x14204A948. Written from the disassembly as a plain
// function.

struct sub_00000001418EB070_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_000000014204A948;   // 0x000000014204A948
void sub_00000001418E9E70(void* pObject, void* pMember);   // 0x00000001418E9E70

// 0x00000001418EB070
sub_00000001418EB070_Object* sub_00000001418EB070(sub_00000001418EB070_Object* pSource, sub_00000001418EB070_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_00000001418E9E70(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_000000014204A948;
    return pDest;
}
