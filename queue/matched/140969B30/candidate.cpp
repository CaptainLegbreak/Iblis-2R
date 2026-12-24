// Accessor shape read from the disassembly.

struct sub_0000000140969B30_Object;

struct sub_0000000140969B30_Table
{
    void* pUnused[7];               // +0x00
    void (*pfnCallback)(sub_0000000140969B30_Object* pObject);   // +0x38
};

struct sub_0000000140969B30_Object
{
    char unk0x00[0x2E0];
    sub_0000000140969B30_Table* pTable;   // +0x2E0
};

// 0x0000000140969B30
void sub_0000000140969B30(sub_0000000140969B30_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
