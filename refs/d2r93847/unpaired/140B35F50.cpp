// Construction on storage that may be null (placement form): runs 0x140B35980 and 0x140A77C40 on the object, then sets the
// vtable 0x141DBD2F0; null storage gives null. Written from the disassembly.


struct sub_0000000140B35F50_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBD2F0;   // 0x0000000141DBD2F0
void sub_0000000140B35980(sub_0000000140B35F50_Object* pObject);   // 0x0000000140B35980
void* sub_0000000140A77C40(void* pObject);   // 0x0000000140A77C40

// 0x0000000140B35F50
sub_0000000140B35F50_Object* sub_0000000140B35F50(sub_0000000140B35F50_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B35980(pObject);
        sub_0000000140A77C40(pObject);
        pObject->pVtable = &g_0000000141DBD2F0;
        return pObject;
    }

    return nullptr;
}
