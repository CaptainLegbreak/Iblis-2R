// Accessor shape read from the disassembly.

struct sub_0000000140969B50_Object;

struct sub_0000000140969B50_Table
{
    void* pUnused[7];               // +0x00
    void (*pfnCallback)(sub_0000000140969B50_Object* pObject);   // +0x38
};

struct sub_0000000140969B50_Object
{
    char unk0x00[0x2E8];
    sub_0000000140969B50_Table* pTable;   // +0x2E8
};

// 0x0000000140969B50
void sub_0000000140969B50(sub_0000000140969B50_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
