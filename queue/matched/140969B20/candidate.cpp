// Accessor shape read from the disassembly.

struct sub_0000000140969B20_Object;

struct sub_0000000140969B20_Table
{
    void* pUnused[6];               // +0x00
    void (*pfnCallback)(sub_0000000140969B20_Object* pObject);   // +0x30
};

struct sub_0000000140969B20_Object
{
    char unk0x00[0x2E0];
    sub_0000000140969B20_Table* pTable;   // +0x2E0
};

// 0x0000000140969B20
void sub_0000000140969B20(sub_0000000140969B20_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
