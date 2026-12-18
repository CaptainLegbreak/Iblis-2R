// Construction on storage that may be null (placement form): runs 0x140B32700 and 0x140B2FF00 on the object, then sets the
// vtable 0x141DBC8D8; null storage gives null. Written from the disassembly.


struct sub_0000000140B33C30_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBC8D8;   // 0x0000000141DBC8D8
void sub_0000000140B32700(sub_0000000140B33C30_Object* pObject);   // 0x0000000140B32700
void* sub_0000000140B2FF00(void* pObject);   // 0x0000000140B2FF00

// 0x0000000140B33C30
sub_0000000140B33C30_Object* sub_0000000140B33C30(sub_0000000140B33C30_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B32700(pObject);
        sub_0000000140B2FF00(pObject);
        pObject->pVtable = &g_0000000141DBC8D8;
        return pObject;
    }

    return nullptr;
}
