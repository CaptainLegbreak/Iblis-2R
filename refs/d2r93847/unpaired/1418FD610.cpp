// Constructor: sets the vtable 0x14204D428, initialises the member at +0x08 (0x141234800), then runs 0x1419030D0 on the object.
// Written from the disassembly as a plain function.

struct sub_00000001418FD610_Object
{
    const void* pVtable;                             // +0x00
    unsigned char aMember[0x8];                      // +0x08
};

extern const void* const g_000000014204D428;   // 0x000000014204D428
void sub_0000000141234800(void* pMember);   // 0x0000000141234800
void sub_00000001419030D0(void* pObject);   // 0x00000001419030D0

// 0x00000001418FD610
sub_00000001418FD610_Object* sub_00000001418FD610(sub_00000001418FD610_Object* pObject)
{
    pObject->pVtable = &g_000000014204D428;
    sub_0000000141234800(pObject->aMember);
    sub_00000001419030D0(pObject);
    return pObject;
}
