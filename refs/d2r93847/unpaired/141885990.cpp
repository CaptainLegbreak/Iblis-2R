// Constructor: sets the vtable 0x14203B790, initialises the member at +0x08 (0x141234800), then runs 0x14133BB50 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141885990_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014203B790;   // 0x000000014203B790
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014133BB50(void* pObject);   // 0x000000014133BB50

// 0x0000000141885990
sub_0000000141885990_Object* sub_0000000141885990(sub_0000000141885990_Object* pObject)
{
    pObject->pVtable = &g_000000014203B790;
    sub_0000000141234800(pObject->aMember);
    sub_000000014133BB50(pObject);
    return pObject;
}
