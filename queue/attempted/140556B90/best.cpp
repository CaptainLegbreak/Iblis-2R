struct Entry_140556B90
{
    char aData[0x60];
};

struct Table_140556B90
{
    char unk0x00[8];
    volatile unsigned int** pPagesBegin;     // 0x08
    volatile unsigned int** pPagesEnd;       // 0x10
    char unk0x18[0x20];
    Entry_140556B90* pEntries;      // 0x38
};

struct Owner_140556B90;
Table_140556B90* sub_000000014058DDA0(Owner_140556B90* pOwner);   // 0x000000014058DDA0
// iblis: differs the verified caller only needed the data at +0x50; this one reads the paged index
Entry_140556B90* sub_0000000140556C20(Table_140556B90* pTable, Owner_140556B90* pOwner, unsigned int nKey);   // 0x0000000140556C20

// Looks nKey up in the owner's paged index (page = bits 8..19, slot = low byte); a filled slot gives the entry
// directly, otherwise the slow path resolves it.
// 0x0000000140556B90
Entry_140556B90* sub_0000000140556B90(Owner_140556B90* pOwner, unsigned int nKey)
{
    Table_140556B90* pTable = sub_000000014058DDA0(pOwner);
    unsigned long long nPage = (nKey >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pTable->pPagesEnd - pTable->pPagesBegin))
    {
        volatile unsigned int* pSlots = pTable->pPagesBegin[nPage];
        if (pSlots)
        {
            unsigned long long nSlot = nKey & 0xFF;
            if ((pSlots[nSlot] & 0xFFFFF) != 0xFFFFF)
                return &pTable->pEntries[pSlots[nSlot]];
        }
    }
    return sub_0000000140556C20(pTable, pOwner, nKey);
}
