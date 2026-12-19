struct Handle_140761B40
{
    int nIndex;                 // 0x0
    unsigned short nSerial;     // 0x4
    unsigned short nTable;      // 0x6
};

struct Slot_140761B40
{
    int nIndex;                 // 0x000
    char pad004[0x154];
    int nRecord;                // 0x158
    char pad15C[0x3C];
    unsigned short nSerial;     // 0x198
    char pad19A[0x26];
};

struct Record_140761B40
{
    char pad00[0x90];
    unsigned short nSerial;     // 0x90
    char pad92[0xE];
};

struct Item
{
    char pad000[0x5F8];
    Slot_140761B40* pSlots;     // 0x5F8
    char pad600[0x4];
    int nSlots;                 // 0x604
    char pad608[0x20];
    Record_140761B40* pRecords; // 0x628
};

extern Item** g_00000001419966F8;   // 0x00000001419966F8
extern const Handle_140761B40 g_0000000141659B68;   // 0x0000000141659B68

// Resolves a slot handle to the handle of the record it points at, or the invalid handle.
// 0x0000000140761B40
Handle_140761B40 sub_0000000140761B40(Handle_140761B40 tHandle)
{
    if (0x800 > tHandle.nTable)
    {
        Item* pItem = g_00000001419966F8[tHandle.nTable];
        if (pItem && (unsigned int)tHandle.nIndex != 0xFFFFFFFFu && tHandle.nIndex >= 0 && tHandle.nIndex < pItem->nSlots)
        {
            if (pItem->pSlots[tHandle.nIndex].nIndex == tHandle.nIndex && pItem->pSlots[tHandle.nIndex].nSerial == tHandle.nSerial)
            {
                int nRecord = pItem->pSlots[tHandle.nIndex].nRecord;
                if (nRecord != -1)
                {
                    Handle_140761B40 tResult;
                    tResult.nIndex = nRecord;
                    tResult.nTable = tHandle.nTable;
                    tResult.nSerial = pItem->pRecords[nRecord].nSerial;
                    return tResult;
                }
            }
        }
    }
    return g_0000000141659B68;
}
