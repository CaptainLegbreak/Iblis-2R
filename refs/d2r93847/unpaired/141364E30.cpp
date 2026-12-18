// Constructor: sets the vtable 0x141FB76D8, initialises the member at +0x08 (0x141234800), then runs 0x141365BA0 on the object.
// Written from the disassembly as a plain function.

struct sub_0000000141364E30_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_0000000141FB76D8;   // 0x0000000141FB76D8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141365BA0(void* pObject);   // 0x0000000141365BA0

// 0x0000000141364E30
sub_0000000141364E30_Object* sub_0000000141364E30(sub_0000000141364E30_Object* pObject)
{
    pObject->pVtable = &g_0000000141FB76D8;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141365BA0(pObject);
    return pObject;
}
