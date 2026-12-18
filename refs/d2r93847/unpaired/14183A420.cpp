// Constructor: sets the vtable 0x14202E3B8, initialises the member at +0x08 (0x141234800), then runs 0x141848AE0 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014183A420_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014202E3B8;   // 0x000000014202E3B8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_0000000141848AE0(void* pObject);   // 0x0000000141848AE0

// 0x000000014183A420
sub_000000014183A420_Object* sub_000000014183A420(sub_000000014183A420_Object* pObject)
{
    pObject->pVtable = &g_000000014202E3B8;
    sub_0000000141234800(pObject->aMember);
    sub_0000000141848AE0(pObject);
    return pObject;
}
