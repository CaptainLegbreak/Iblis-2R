// Constructor: sets the vtable 0x1420545D8, initialises the member at +0x08 (0x141234800), then runs 0x141929C20 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001419292A0_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_00000001420545D8;   // 0x00000001420545D8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141929C20(void* pObject);   // 0x0000000141929C20

// 0x00000001419292A0
sub_00000001419292A0_Object* sub_00000001419292A0(sub_00000001419292A0_Object* pObject)
{
    pObject->pVtable = &g_00000001420545D8;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141929C20(pObject);
    return pObject;
}
