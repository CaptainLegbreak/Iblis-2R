// Derived constructor: runs the base constructor 0x140C40F50, sets the vtable 0x141DD6AB0 and clears the two
// pointers at +0x70/+0x78. Written from the disassembly as a plain function.

struct sub_0000000140C41C90_Object
{
    const void* pVtable;                             // +0x00
    char _unk0x08[0x68];
    void* pFirst;                                    // +0x70
    void* pSecond;                                   // +0x78
};

void sub_0000000140C40F50(sub_0000000140C41C90_Object* pObject);   // 0x0000000140C40F50
extern const void* const g_0000000141DD6AB0;   // 0x0000000141DD6AB0

// 0x0000000140C41C90
sub_0000000140C41C90_Object* sub_0000000140C41C90(sub_0000000140C41C90_Object* pObject)
{
    sub_0000000140C40F50(pObject);
    pObject->pVtable = &g_0000000141DD6AB0;
    pObject->pFirst = nullptr;
    pObject->pSecond = nullptr;
    return pObject;
}
