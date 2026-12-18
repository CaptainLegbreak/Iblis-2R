// Copy constructor: copies the base (0x141148B10), sets the vtable 0x141E6E530 and copies the pointer at +0x18.
// Written from the disassembly.

struct sub_00000001411420A0_Object
{
    const void* pVtable;                             // +0x00
    char _unk0x08[0x10];
    void* p18;                                       // +0x18
};

extern const void* const g_0000000141E6E530;   // 0x0000000141E6E530
void sub_0000000141148B10(sub_00000001411420A0_Object* pObject, const sub_00000001411420A0_Object* pOther);   // 0x0000000141148B10

// 0x00000001411420A0
sub_00000001411420A0_Object* sub_00000001411420A0(sub_00000001411420A0_Object* pObject, const sub_00000001411420A0_Object* pOther)
{
    sub_0000000141148B10(pObject, pOther);
    pObject->pVtable = &g_0000000141E6E530;
    pObject->p18 = pOther->p18;
    return pObject;
}
