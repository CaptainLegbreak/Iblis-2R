// Construction on storage that may be null (placement form): runs 0x140B32820 and 0x140B2FF00 on the object, then sets the
// vtable 0x141DBCA28; null storage gives null. Written from the disassembly.


struct sub_0000000140B33CB0_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBCA28;   // 0x0000000141DBCA28
void sub_0000000140B32820(sub_0000000140B33CB0_Object* pObject);   // 0x0000000140B32820
void* sub_0000000140B2FF00(void* pObject);   // 0x0000000140B2FF00

// 0x0000000140B33CB0
sub_0000000140B33CB0_Object* sub_0000000140B33CB0(sub_0000000140B33CB0_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B32820(pObject);
        sub_0000000140B2FF00(pObject);
        pObject->pVtable = &g_0000000141DBCA28;
        return pObject;
    }

    return nullptr;
}
