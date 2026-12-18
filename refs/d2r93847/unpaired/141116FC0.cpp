// Constructor: sets the vtable 0x141E66C70 and the member vtable 0x141D1BBB0 at +0x28, the 16-bit kind at +0x30 to
// 2, then runs 0x1411175E0. Written from the disassembly.

struct sub_0000000141116FC0_Object
{
    const void* pVtable;                             // +0x00
    char _unk0x08[0x20];
    const void* pMemberVtable;                       // +0x28
    unsigned short nKind;                            // +0x30
};

extern const void* const g_0000000141E66C70;   // 0x0000000141E66C70
extern const void* const g_0000000141D1BBB0;   // 0x0000000141D1BBB0
void sub_00000001411175E0(sub_0000000141116FC0_Object* pObject);   // 0x00000001411175E0

// 0x0000000141116FC0
sub_0000000141116FC0_Object* sub_0000000141116FC0(sub_0000000141116FC0_Object* pObject)
{
    pObject->pVtable = &g_0000000141E66C70;
    pObject->pMemberVtable = &g_0000000141D1BBB0;
    pObject->nKind = 2;
    sub_00000001411175E0(pObject);
    return pObject;
}
