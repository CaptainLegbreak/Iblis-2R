// Constructor: sets the vtable 0x1420BDFD0, initialises the member at +0x08 (0x141234800), then runs 0x141B37390 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141B28360_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_00000001420BDFD0;   // 0x00000001420BDFD0
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141B37390(void* pObject);   // 0x0000000141B37390

// 0x0000000141B28360
sub_0000000141B28360_Object* sub_0000000141B28360(sub_0000000141B28360_Object* pObject)
{
    pObject->pVtable = &g_00000001420BDFD0;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141B37390(pObject);
    return pObject;
}
