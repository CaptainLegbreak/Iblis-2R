// Construction on storage that may be null (placement form): runs 0x140B27B80 and 0x140A77C40 on the object, then sets the
// vtable 0x141DBA5E0; null storage gives null. Written from the disassembly.


struct sub_0000000140B283D0_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBA5E0;   // 0x0000000141DBA5E0
void sub_0000000140B27B80(sub_0000000140B283D0_Object* pObject);   // 0x0000000140B27B80
void* sub_0000000140A77C40(void* pObject);   // 0x0000000140A77C40

// 0x0000000140B283D0
sub_0000000140B283D0_Object* sub_0000000140B283D0(sub_0000000140B283D0_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B27B80(pObject);
        sub_0000000140A77C40(pObject);
        pObject->pVtable = &g_0000000141DBA5E0;
        return pObject;
    }

    return nullptr;
}
