// Calls the first function of the table at +0x2E8 with the object itself.

struct sub_00000001409DC750_Object;

struct sub_00000001409DC750_Table
{
    void (*pfnFirst)(sub_00000001409DC750_Object* pObject);   // +0x00
};

struct sub_00000001409DC750_Object
{
    char unk0x00[0x2E8];
    sub_00000001409DC750_Table* pTable;   // +0x2E8
};

// 0x00000001409DC750
void sub_00000001409DC750(sub_00000001409DC750_Object* pObject)
{
    return pObject->pTable->pfnFirst(pObject);
}
