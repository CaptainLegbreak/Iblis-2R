// Construction on storage that may be null (placement form): runs 0x140B18880 and 0x140A73C00 on the object, then sets the
// vtable 0x141DB7F40; null storage gives null. Written from the disassembly.


struct sub_0000000140B18DD0_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DB7F40;   // 0x0000000141DB7F40
void sub_0000000140B18880(sub_0000000140B18DD0_Object* pObject);   // 0x0000000140B18880
void sub_0000000140A73C00(sub_0000000140B18DD0_Object* pObject);   // 0x0000000140A73C00

// 0x0000000140B18DD0
sub_0000000140B18DD0_Object* sub_0000000140B18DD0(sub_0000000140B18DD0_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140B18880(pObject);
        sub_0000000140A73C00(pObject);
        pObject->pVtable = &g_0000000141DB7F40;
        return pObject;
    }

    return nullptr;
}
