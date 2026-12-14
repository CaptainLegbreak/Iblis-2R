struct Entry_14052E920
{
    char unk0x00[0x2C];
};

union Slot_14052E920
{
    unsigned int nValue;
    struct
    {
        unsigned int nIndex : 20;
        unsigned int nSerial : 12;
    };
};

struct Pages_14052E920
{
    Slot_14052E920** pBegin;                    // 0x00
    Slot_14052E920** pEnd;                      // 0x08

    unsigned long long size() const { return pEnd - pBegin; }
    Slot_14052E920* operator[](unsigned long long nIndex) const { return pBegin[nIndex]; }
};

// A paged id table: id bits 8..19 pick a page, the low byte picks a slot whose low 20 bits are 0xFFFFF when empty.
struct Table_14052E920
{
    char unk0x00[0x08];
    Pages_14052E920 tPages;                     // 0x08
    char unk0x18[0x38 - 0x18];
    Entry_14052E920* pEntries;                  // 0x38
};

struct Owner_14052E920;

Table_14052E920* sub_0000000140536100(Owner_14052E920* pOwner);   // 0x0000000140536100
Entry_14052E920* sub_000000014052E9B0(Table_14052E920* pTable, Owner_14052E920* pOwner, unsigned int nId);   // 0x000000014052E9B0

// Returns the entry for nId from the owner's table, or hands the lookup to the slow path (0x14052E9B0).
// 0x000000014052E920
Entry_14052E920* sub_000000014052E920(Owner_14052E920* pOwner, unsigned int nId)
{
    Table_14052E920* pTable = sub_0000000140536100(pOwner);
    unsigned long long nPage = (nId >> 8) & 0xFFF;
    if (nPage < pTable->tPages.size())
    {
        if (Slot_14052E920* pPage = pTable->tPages[nPage])
        {
            const Slot_14052E920& tSlot = pPage[(unsigned char)nId];
            if (tSlot.nIndex != 0xFFFFF)
                return &pTable->pEntries[tSlot.nValue];
        }
    }
    return sub_000000014052E9B0(pTable, pOwner, nId);
}
