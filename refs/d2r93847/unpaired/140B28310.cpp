// Construction on storage that may be null (placement form): runs 0x140B27840 and 0x140A77C40 on the object, then sets the
// vtable 0x141DBAEF8; null storage gives null. Written from the disassembly.


struct sub_0000000140B28310_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBAEF8;   // 0x0000000141DBAEF8
void sub_0000000140B27840(sub_0000000140B28310_Object* pObject);   // 0x0000000140B27840
void* sub_0000000140A77C40(void* pObject);   // 0x0000000140A77C40

// 0x0000000140B28310
sub_0000000140B28310_Object* sub_0000000140B28310(sub_0000000140B28310_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B27840(pObject);
        sub_0000000140A77C40(pObject);
        pObject->pVtable = &g_0000000141DBAEF8;
        return pObject;
    }

    return nullptr;
}
