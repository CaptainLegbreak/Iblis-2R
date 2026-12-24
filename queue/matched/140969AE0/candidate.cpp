// Calls the function at 0x10 of the table at +0x2E0 with the object itself.

struct sub_0000000140969AE0_Object;

struct sub_0000000140969AE0_Table
{
    void* pUnused[2];               // +0x00
    void (*pfnThird)(sub_0000000140969AE0_Object* pObject);   // +0x10
};

struct sub_0000000140969AE0_Object
{
    char unk0x00[0x2E0];
    sub_0000000140969AE0_Table* pTable;   // +0x2E0
};

// 0x0000000140969AE0
void sub_0000000140969AE0(sub_0000000140969AE0_Object* pObject)
{
    return pObject->pTable->pfnThird(pObject);
}
