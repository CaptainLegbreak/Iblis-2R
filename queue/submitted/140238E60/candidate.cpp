struct Entry_0000000140238E60
{
    char _unk0x00[0x10];
    unsigned long long nValue;              // 0x10: a pointer, or a tagged value when bit 0 is set
};

struct Table_0000000140238E60
{
    virtual void Remove(unsigned long long nValue);   // slot 0

    char tList[0x18];                       // 0x08
    int nCount;                             // 0x20
    char _unk0x24[0x4];
    unsigned int nEntries;                  // 0x28
    char _unk0x2C[0x4];
    Entry_0000000140238E60* pEntries;       // 0x30
};

struct Owner_0000000140238E60
{
    char _unk0x00[0x98];
    Table_0000000140238E60 tTable;          // 0x98
};

struct ListNode;

void sub_000000014023A3B0(ListNode* pNode);   // 0x000000014023A3B0

// Empties the table: clears its list, then removes each entry again until it no longer holds a real pointer.
// 0x0000000140238E60
void sub_0000000140238E60(Owner_0000000140238E60* pOwner)
{
    Table_0000000140238E60* pTable = &pOwner->tTable;
    pTable->nCount = 0;
    sub_000000014023A3B0((ListNode*)pTable->tList);
    for (unsigned int i = 0; i < pTable->nEntries; ++i)
    {
        unsigned long long nValue;
        while (nValue = pTable->pEntries[i].nValue, !(nValue & 1) && nValue != 0)
            pTable->Remove(nValue);
    }
}
