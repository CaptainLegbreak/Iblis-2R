// Construction on storage that may be null (placement form): runs 0x140B27720 and 0x140A77C40 on the object, then sets the
// vtable 0x141DBA7D8; null storage gives null. Written from the disassembly.


struct sub_0000000140B28280_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBA7D8;   // 0x0000000141DBA7D8
void sub_0000000140B27720(sub_0000000140B28280_Object* pObject);   // 0x0000000140B27720
void* sub_0000000140A77C40(void* pObject);   // 0x0000000140A77C40

// 0x0000000140B28280
sub_0000000140B28280_Object* sub_0000000140B28280(sub_0000000140B28280_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B27720(pObject);
        sub_0000000140A77C40(pObject);
        pObject->pVtable = &g_0000000141DBA7D8;
        return pObject;
    }

    return nullptr;
}
