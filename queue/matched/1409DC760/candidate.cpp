// Accessor shape read from the disassembly.

struct sub_00000001409DC760_Object;

struct sub_00000001409DC760_Table
{
    void* pUnused[7];               // +0x00
    void (*pfnCallback)(sub_00000001409DC760_Object* pObject);   // +0x38
};

struct sub_00000001409DC760_Object
{
    char unk0x00[0x2E8];
    sub_00000001409DC760_Table* pTable;   // +0x2E8
};

// 0x00000001409DC760
void sub_00000001409DC760(sub_00000001409DC760_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
