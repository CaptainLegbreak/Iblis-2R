// Accessor shape read from the disassembly.

struct sub_0000000140969B10_Object;

struct sub_0000000140969B10_Table
{
    void* pUnused[5];               // +0x00
    void (*pfnCallback)(sub_0000000140969B10_Object* pObject);   // +0x28
};

struct sub_0000000140969B10_Object
{
    char unk0x00[0x2E0];
    sub_0000000140969B10_Table* pTable;   // +0x2E0
};

// 0x0000000140969B10
void sub_0000000140969B10(sub_0000000140969B10_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
