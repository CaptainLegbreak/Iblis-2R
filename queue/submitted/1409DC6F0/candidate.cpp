// Calls the function at 0x10 of the table at +0x2E0 with the object itself.

struct sub_00000001409DC6F0_Object;

struct sub_00000001409DC6F0_Table
{
    void* pUnused[2];               // +0x00
    void (*pfnThird)(sub_00000001409DC6F0_Object* pObject);   // +0x10
};

struct sub_00000001409DC6F0_Object
{
    char unk0x00[0x2E0];
    sub_00000001409DC6F0_Table* pTable;   // +0x2E0
};

// 0x00000001409DC6F0
void sub_00000001409DC6F0(sub_00000001409DC6F0_Object* pObject)
{
    return pObject->pTable->pfnThird(pObject);
}
