// Construction on storage that may be null (placement form): runs 0x140AB6E60 and 0x140A77C40 on the object, then sets the
// vtable 0x141DAB610; null storage gives null. Written from the disassembly.


struct sub_0000000140AB8D70_Object
{
    const void* pVtable;                             // +0x00
};

extern const void* const g_0000000141DAB610;   // 0x0000000141DAB610
void sub_0000000140AB6E60(sub_0000000140AB8D70_Object* pObject);   // 0x0000000140AB6E60
void* sub_0000000140A77C40(void* pObject);   // 0x0000000140A77C40

// 0x0000000140AB8D70
sub_0000000140AB8D70_Object* sub_0000000140AB8D70(sub_0000000140AB8D70_Object* pObject)
{
    if (pObject)
    {
        sub_0000000140AB6E60(pObject);
        sub_0000000140A77C40(pObject);
        pObject->pVtable = &g_0000000141DAB610;
        return pObject;
    }

    return nullptr;
}
