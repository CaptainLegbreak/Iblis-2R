// Constructor: sets the vtable 0x141FB7980, initialises the member at +0x08 (0x141234800), then runs 0x141366C50 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141366010_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FB7980;   // 0x0000000141FB7980
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141366C50(void* pObject);   // 0x0000000141366C50

// 0x0000000141366010
sub_0000000141366010_Object* sub_0000000141366010(sub_0000000141366010_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB7980;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141366C50(pObject);
    return pObject;
}
