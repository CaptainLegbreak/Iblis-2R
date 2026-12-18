// Construction on storage that may be null (placement form): runs 0x140B325E0 and 0x140B2FF00 on the object, then sets the
// vtable 0x141DBCB78; null storage gives null. Written from the disassembly.


struct sub_0000000140B33BB0_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBCB78;   // 0x0000000141DBCB78
void sub_0000000140B325E0(sub_0000000140B33BB0_Object* pObject);   // 0x0000000140B325E0
void* sub_0000000140B2FF00(void* pObject);   // 0x0000000140B2FF00

// 0x0000000140B33BB0
sub_0000000140B33BB0_Object* sub_0000000140B33BB0(sub_0000000140B33BB0_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B325E0(pObject);
        sub_0000000140B2FF00(pObject);
        pObject->pVtable = &g_0000000141DBCB78;
        return pObject;
    }

    return nullptr;
}
