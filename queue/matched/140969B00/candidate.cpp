// Accessor shape read from the disassembly.

struct sub_0000000140969B00_Object;

struct sub_0000000140969B00_Table
{
    void* pUnused[4];               // +0x00
    void (*pfnCallback)(sub_0000000140969B00_Object* pObject);   // +0x20
};

struct sub_0000000140969B00_Object
{
    char unk0x00[0x2E0];
    sub_0000000140969B00_Table* pTable;   // +0x2E0
};

// 0x0000000140969B00
void sub_0000000140969B00(sub_0000000140969B00_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
