// Calls the function at 0x18 of the table at +0x2E0 with the object itself.

struct sub_00000001409DC700_Object;

struct sub_00000001409DC700_Table
{
    void* pUnused[3];               // +0x00
    void (*pfnFourth)(sub_00000001409DC700_Object* pObject);   // +0x18
};

struct sub_00000001409DC700_Object
{
    char unk0x00[0x2E0];
    sub_00000001409DC700_Table* pTable;   // +0x2E0
};

// 0x00000001409DC700
void sub_00000001409DC700(sub_00000001409DC700_Object* pObject)
{
    return pObject->pTable->pfnFourth(pObject);
}
