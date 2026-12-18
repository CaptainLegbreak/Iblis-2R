// Constructor: sets the vtable 0x142053340, initialises the member at +0x08 (0x141234800), then runs 0x1419263D0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141923530_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000142053340;   // 0x0000000142053340
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_00000001419263D0(void* pObject);   // 0x00000001419263D0

// 0x0000000141923530
sub_0000000141923530_Object* sub_0000000141923530(sub_0000000141923530_Object* pObject)
{
    pObject->pVtable = &g_0000000142053340;
    sub_0000000141234800(pObject->aMember);
    sub_00000001419263D0(pObject);
    return pObject;
}
