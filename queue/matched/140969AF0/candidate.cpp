// Calls the function at 0x18 of the table at +0x2E0 with the object itself.

struct sub_0000000140969AF0_Object;

struct sub_0000000140969AF0_Table
{
    void* pUnused[3];               // +0x00
    void (*pfnFourth)(sub_0000000140969AF0_Object* pObject);   // +0x18
};

struct sub_0000000140969AF0_Object
{
    char unk0x00[0x2E0];
    sub_0000000140969AF0_Table* pTable;   // +0x2E0
};

// 0x0000000140969AF0
void sub_0000000140969AF0(sub_0000000140969AF0_Object* pObject)
{
    return pObject->pTable->pfnFourth(pObject);
}
