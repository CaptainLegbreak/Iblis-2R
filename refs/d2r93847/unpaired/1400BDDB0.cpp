// Copies the callable into the storage at pDest (placement copy construction): sets the base vtable 0x141CB8D50,
// copy-constructs the member at +0x08 (0x1400BB040), then the final vtable 0x141CC26B8. Written from the disassembly as a plain
// function.

struct sub_00000001400BDDB0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141CB8D50;   // 0x0000000141CB8D50
extern const void* const g_0000000141CC26B8;   // 0x0000000141CC26B8
void sub_00000001400BB040(void* pObject, void* pMember);   // 0x00000001400BB040

// 0x00000001400BDDB0
sub_00000001400BDDB0_Object* sub_00000001400BDDB0(sub_00000001400BDDB0_Object* pSource, sub_00000001400BDDB0_Object* pDest)
{
    pDest->pVtable = &g_0000000141CB8D50;
    sub_00000001400BB040(pDest->aMember, pSource->aMember);
    pDest->pVtable = &g_0000000141CC26B8;
    return pDest;
}
