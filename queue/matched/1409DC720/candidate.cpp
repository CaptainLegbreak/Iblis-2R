// Accessor shape read from the disassembly.

struct sub_00000001409DC720_Object;

struct sub_00000001409DC720_Table
{
    void* pUnused[5];               // +0x00
    void (*pfnCallback)(sub_00000001409DC720_Object* pObject);   // +0x28
};

struct sub_00000001409DC720_Object
{
    char unk0x00[0x2E0];
    sub_00000001409DC720_Table* pTable;   // +0x2E0
};

// 0x00000001409DC720
void sub_00000001409DC720(sub_00000001409DC720_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
