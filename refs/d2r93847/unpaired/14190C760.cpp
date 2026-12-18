// Constructor: sets the vtable 0x14204FBC8, initialises the member at +0x08 (0x141234800), then runs 0x14190E440 on the object.
// Written from the disassembly as a plain function.

struct sub_000000014190C760_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014204FBC8;   // 0x000000014204FBC8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_000000014190E440(void* pObject);   // 0x000000014190E440

// 0x000000014190C760
sub_000000014190C760_Object* sub_000000014190C760(sub_000000014190C760_Object* pObject)
{
    pObject->pVtable = &g_000000014204FBC8;
    sub_0000000141234800(pObject->aMember);
    sub_000000014190E440(pObject);
    return pObject;
}
