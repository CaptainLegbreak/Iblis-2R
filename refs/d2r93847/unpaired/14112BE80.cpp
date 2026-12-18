// Frees a two-level allocation: the block the +0x08 record points to, the record, then the object itself (all
// through 0x141A64A20). Written from the disassembly.

struct sub_000000014112BE80_Record
{
    void* pBlock;                                    // +0x00
};

struct sub_000000014112BE80_Object
{
    char _unk0x00[0x8];
    sub_000000014112BE80_Record* pRecord;            // +0x08
};

void sub_0000000141A64A20(void* pObject);   // 0x0000000141A64A20

// 0x000000014112BE80
void sub_000000014112BE80(sub_000000014112BE80_Object* pObject)
{
    sub_0000000141A64A20(pObject->pRecord->pBlock);
    sub_0000000141A64A20(pObject->pRecord);
    sub_0000000141A64A20(pObject);
}
