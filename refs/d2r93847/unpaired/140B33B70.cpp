// Construction on storage that may be null (placement form): runs 0x140B32550 and 0x140B2FF00 on the object, then sets the
// vtable 0x141DBCAD0; null storage gives null. Written from the disassembly.


struct sub_0000000140B33B70_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBCAD0;   // 0x0000000141DBCAD0
void sub_0000000140B32550(sub_0000000140B33B70_Object* pObject);   // 0x0000000140B32550
void* sub_0000000140B2FF00(void* pObject);   // 0x0000000140B2FF00

// 0x0000000140B33B70
sub_0000000140B33B70_Object* sub_0000000140B33B70(sub_0000000140B33B70_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B32550(pObject);
        sub_0000000140B2FF00(pObject);
        pObject->pVtable = &g_0000000141DBCAD0;
        return pObject;
    }

    return nullptr;
}
