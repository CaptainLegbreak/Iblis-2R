struct Entry_00000001401F41B0
{
    char _unk0x00[0x10];
    unsigned long long nValue;              // 0x10: a pointer, or a tagged value when bit 0 is set
};

struct Table_00000001401F41B0
{
    virtual void Remove(unsigned long long nValue);   // slot 0

    char tList[0x18];                       // 0x08
    int nCount;                             // 0x20
    char _unk0x24[0x4];
    unsigned int nEntries;                  // 0x28
    char _unk0x2C[0x4];
    Entry_00000001401F41B0* pEntries;       // 0x30
};

struct Owner_00000001401F41B0
{
    char _unk0x00[0x98];
    Table_00000001401F41B0 tTable;          // 0x98
};

struct ListNode;

void sub_00000001401F5700(ListNode* pNode);   // 0x00000001401F5700

// Empties the table: clears its list, then removes each entry again until it no longer holds a real pointer.
// 0x00000001401F41B0
void sub_00000001401F41B0(Owner_00000001401F41B0* pOwner)
{
    Table_00000001401F41B0* pTable = &pOwner->tTable;
    pTable->nCount = 0;
    sub_00000001401F5700((ListNode*)pTable->tList);
    for (unsigned int i = 0; i < pTable->nEntries; ++i)
    {
        unsigned long long nValue;
        while (nValue = pTable->pEntries[i].nValue, !(nValue & 1) && nValue != 0)
            pTable->Remove(nValue);
    }
}
