// Constructor: sets the vtable 0x141E66F40, clears +0x08..+0x27 and runs 0x14111A450. Written from the disassembly
// as a plain function.

struct sub_000000014111A190_Object
{
    const void* pVtable;                             // +0x00
    void* p08;                                       // +0x08
    void* p10;                                       // +0x10
    void* p18;                                       // +0x18
    void* p20;                                       // +0x20
};

extern const void* const g_0000000141E66F40;   // 0x0000000141E66F40
void sub_000000014111A450(sub_000000014111A190_Object* pObject);   // 0x000000014111A450

// 0x000000014111A190
sub_000000014111A190_Object* sub_000000014111A190(sub_000000014111A190_Object* pObject)
{
    pObject->pVtable = &g_0000000141E66F40;
    pObject->p08 = nullptr;
    pObject->p10 = nullptr;
    pObject->p18 = nullptr;
    pObject->p20 = nullptr;
    sub_000000014111A450(pObject);
    return pObject;
}
