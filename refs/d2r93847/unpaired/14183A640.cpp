// Constructor: sets the vtable 0x14202E028, initialises the member at +0x08 (0x141234800), then runs 0x14135F800 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014183A640_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014202E028;   // 0x000000014202E028
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014135F800(void* pObject);   // 0x000000014135F800

// 0x000000014183A640
sub_000000014183A640_Object* sub_000000014183A640(sub_000000014183A640_Object* pObject)
{
    pObject->pVtable = &g_000000014202E028;
    sub_0000000141234800(pObject->aMember);
    sub_000000014135F800(pObject);
    return pObject;
}
