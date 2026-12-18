// Constructor: runs the base constructor 0x141595140, then sets the vtable 0x141FEF428, clears +0xE8 and sets the
// flag at +0x170. Written from the disassembly as a plain function.

struct sub_00000001415D4AD0_Object
{
    const void* pVtable;                             // +0x000
    char _unk0x008[0xE0];
    int nE8;                                         // +0x0E8
    char _unk0x0EC[0x84];
    bool b170;                                       // +0x170
};

extern const void* const g_0000000141FEF428;   // 0x0000000141FEF428
void sub_0000000141595140(sub_00000001415D4AD0_Object* pObject);   // 0x0000000141595140

// 0x00000001415D4AD0
sub_00000001415D4AD0_Object* sub_00000001415D4AD0(sub_00000001415D4AD0_Object* pObject)
{
    sub_0000000141595140(pObject);
    pObject->nE8 = 0;
    pObject->pVtable = &g_0000000141FEF428;
    pObject->b170 = true;
    return pObject;
}
