// Construction on storage that may be null (placement form): runs 0x140AB6EF0 and 0x140A77C40 on the object, then sets the
// vtable 0x141DAB918; null storage gives null. Written from the disassembly.


struct sub_0000000140AB8DC0_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DAB918;   // 0x0000000141DAB918
void sub_0000000140AB6EF0(sub_0000000140AB8DC0_Object* pObject);   // 0x0000000140AB6EF0
void* sub_0000000140A77C40(void* pObject);   // 0x0000000140A77C40

// 0x0000000140AB8DC0
sub_0000000140AB8DC0_Object* sub_0000000140AB8DC0(sub_0000000140AB8DC0_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140AB6EF0(pObject);
        sub_0000000140A77C40(pObject);
        pObject->pVtable = &g_0000000141DAB918;
        return pObject;
    }

    return nullptr;
}
