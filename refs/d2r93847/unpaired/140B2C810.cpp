// Construction on storage that may be null (placement form): runs 0x140B2C5B0 and 0x140A77C40 on the object, then sets the
// vtable 0x141DBBB70; null storage gives null. Written from the disassembly.


struct sub_0000000140B2C810_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DBBB70;   // 0x0000000141DBBB70
void sub_0000000140B2C5B0(sub_0000000140B2C810_Object* pObject);   // 0x0000000140B2C5B0
void* sub_0000000140A77C40(void* pObject);   // 0x0000000140A77C40

// 0x0000000140B2C810
sub_0000000140B2C810_Object* sub_0000000140B2C810(sub_0000000140B2C810_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B2C5B0(pObject);
        sub_0000000140A77C40(pObject);
        pObject->pVtable = &g_0000000141DBBB70;
        return pObject;
    }

    return nullptr;
}
