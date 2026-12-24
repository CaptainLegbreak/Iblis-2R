// Calls the first function of the table at +0x2E8 with the object itself.

struct sub_0000000140969B40_Object;

struct sub_0000000140969B40_Table
{
    void (*pfnFirst)(sub_0000000140969B40_Object* pObject);   // +0x00
};

struct sub_0000000140969B40_Object
{
    char unk0x00[0x2E8];
    sub_0000000140969B40_Table* pTable;   // +0x2E8
};

// 0x0000000140969B40
void sub_0000000140969B40(sub_0000000140969B40_Object* pObject)
{
    return pObject->pTable->pfnFirst(pObject);
}
