// Constructor: sets the vtable 0x14202B628, initialises the member at +0x08 (0x141234800), then runs 0x141834B50 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014181EB50_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014202B628;   // 0x000000014202B628
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141834B50(void* pObject);   // 0x0000000141834B50

// 0x000000014181EB50
sub_000000014181EB50_Object* sub_000000014181EB50(sub_000000014181EB50_Object* pObject)
{
    pObject->pVtable = &g_000000014202B628;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141834B50(pObject);
    return pObject;
}
