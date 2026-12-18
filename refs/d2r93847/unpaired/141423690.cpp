// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x141422290), then the final vtable 0x141FC95B8. Written from the disassembly as a plain
// function.

struct sub_0000000141423690_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000141FC95B8;   // 0x0000000141FC95B8
void sub_0000000141422290(void* pObject, void* pMember);   // 0x0000000141422290

// 0x0000000141423690
sub_0000000141423690_Object* sub_0000000141423690(sub_0000000141423690_Object* pSource, sub_0000000141423690_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_0000000141422290(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141FC95B8;
    return pDest;
}
