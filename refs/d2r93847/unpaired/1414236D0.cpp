// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x141422330), then the final vtable 0x141FC9588. Written from the disassembly as a plain
// function.

struct sub_00000001414236D0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000141FC9588;   // 0x0000000141FC9588
void sub_0000000141422330(void* pObject, void* pMember);   // 0x0000000141422330

// 0x00000001414236D0
sub_00000001414236D0_Object* sub_00000001414236D0(sub_00000001414236D0_Object* pSource, sub_00000001414236D0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_0000000141422330(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141FC9588;
    return pDest;
}
