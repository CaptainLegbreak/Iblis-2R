// Accessor shape read from the disassembly.

struct sub_00000001409DC740_Object;

struct sub_00000001409DC740_Table
{
    void* pUnused[7];               // +0x00
    void (*pfnCallback)(sub_00000001409DC740_Object* pObject);   // +0x38
};

struct sub_00000001409DC740_Object
{
    char unk0x00[0x2E0];
    sub_00000001409DC740_Table* pTable;   // +0x2E0
};

// 0x00000001409DC740
void sub_00000001409DC740(sub_00000001409DC740_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
