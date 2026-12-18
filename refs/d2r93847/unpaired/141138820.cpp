struct sub_0000000141138820_Object
{
    const void* pVTable;                             // +0x00
    char tMember[0x8];                               // +0x08
};

void sub_00000001410FFEE0(void* pMember);   // 0x00000001410FFEE0
extern const void* const g_0000000141E6DB90;   // 0x0000000141E6DB90

// Constructor written as a plain function: the vtable store, then the member at +0x08 is constructed.
// 0x0000000141138820
sub_0000000141138820_Object* sub_0000000141138820(sub_0000000141138820_Object* pObject)
{
    pObject->pVTable = &g_0000000141E6DB90;
    sub_00000001410FFEE0(pObject->tMember);
    return pObject;
}
