// Constructor: sets the vtable 0x142058C68, initialises the member at +0x08 (0x141234800), then runs 0x1419142C0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141940F00_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000142058C68;   // 0x0000000142058C68
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_00000001419142C0(void* pObject);   // 0x00000001419142C0

// 0x0000000141940F00
sub_0000000141940F00_Object* sub_0000000141940F00(sub_0000000141940F00_Object* pObject)
{
    pObject->pVtable = &g_0000000142058C68;
    sub_0000000141234800(pObject->aMember);
    sub_00000001419142C0(pObject);
    return pObject;
}
