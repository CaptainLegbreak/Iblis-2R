struct sub_00000001415FB830_Object
{
    const void* pVTable;                             // +0x00
    char _unk0x08[0x70];
    int nState;                                      // +0x78
};

void sub_00000001415E2B90(sub_00000001415FB830_Object* pObject);   // 0x00000001415E2B90
extern const void* const g_0000000141FF0EE8;   // 0x0000000141FF0EE8

// Constructor written as a plain function: the base constructor, then the vtable and +0x78.
// 0x00000001415FB830
sub_00000001415FB830_Object* sub_00000001415FB830(sub_00000001415FB830_Object* pObject)
{
    sub_00000001415E2B90(pObject);
    pObject->pVTable = &g_0000000141FF0EE8;
    pObject->nState = 0;
    return pObject;
}
