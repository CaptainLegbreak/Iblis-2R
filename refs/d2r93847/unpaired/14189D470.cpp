// Constructor: sets the vtable 0x14203F230, initialises the member at +0x08 (0x141234800), then runs 0x14189E690 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014189D470_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014203F230;   // 0x000000014203F230
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014189E690(void* pObject);   // 0x000000014189E690

// 0x000000014189D470
sub_000000014189D470_Object* sub_000000014189D470(sub_000000014189D470_Object* pObject)
{
    pObject->pVtable = &g_000000014203F230;
    sub_0000000141234800(pObject->aMember);
    sub_000000014189E690(pObject);
    return pObject;
}
