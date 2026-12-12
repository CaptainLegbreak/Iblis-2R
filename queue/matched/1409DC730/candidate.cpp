// Accessor shape read from the disassembly.

struct sub_00000001409DC730_Object;

struct sub_00000001409DC730_Table
{
    void* pUnused[6];               // +0x00
    void (*pfnCallback)(sub_00000001409DC730_Object* pObject);   // +0x30
};

struct sub_00000001409DC730_Object
{
    char unk0x00[0x2E0];
    sub_00000001409DC730_Table* pTable;   // +0x2E0
};

// 0x00000001409DC730
void sub_00000001409DC730(sub_00000001409DC730_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
