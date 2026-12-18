// Constructor: sets the vtable 0x14204C0C8, initialises the member at +0x08 (0x141234800), then runs 0x1418F6240 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001418F4290_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014204C0C8;   // 0x000000014204C0C8
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_00000001418F6240(void* pObject);   // 0x00000001418F6240

// 0x00000001418F4290
sub_00000001418F4290_Object* sub_00000001418F4290(sub_00000001418F4290_Object* pObject)
{
    pObject->pVtable = &g_000000014204C0C8;
    sub_0000000141234800(pObject->aMember);
    sub_00000001418F6240(pObject);
    return pObject;
}
