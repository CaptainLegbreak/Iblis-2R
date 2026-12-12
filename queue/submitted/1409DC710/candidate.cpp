// Accessor shape read from the disassembly.

struct sub_00000001409DC710_Object;

struct sub_00000001409DC710_Table
{
    void* pUnused[4];               // +0x00
    void (*pfnCallback)(sub_00000001409DC710_Object* pObject);   // +0x20
};

struct sub_00000001409DC710_Object
{
    char unk0x00[0x2E0];
    sub_00000001409DC710_Table* pTable;   // +0x2E0
};

// 0x00000001409DC710
void sub_00000001409DC710(sub_00000001409DC710_Object* pObject)
{
    return pObject->pTable->pfnCallback(pObject);
}
