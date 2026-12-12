// Initialises a record: stores its owner and clears every other field.

struct RecordOwner;

struct ClearedRecord
{
    int nState;                 // 0x00
    void* aSlots[9];            // 0x08
    int nCount;                 // 0x50
    void* pExtra;               // 0x58
    RecordOwner* pOwner;        // 0x60
};

// 0x00000001407EEC90
ClearedRecord* sub_00000001407EEC90(ClearedRecord* pRecord, RecordOwner* pOwner)
{
    pRecord->pOwner = pOwner;
    pRecord->nState = 0;
    pRecord->aSlots[0] = nullptr;
    pRecord->aSlots[1] = nullptr;
    pRecord->aSlots[2] = nullptr;
    pRecord->aSlots[3] = nullptr;
    pRecord->aSlots[4] = nullptr;
    pRecord->aSlots[5] = nullptr;
    pRecord->aSlots[6] = nullptr;
    pRecord->aSlots[7] = nullptr;
    pRecord->aSlots[8] = nullptr;
    pRecord->nCount = 0;
    pRecord->pExtra = nullptr;
    return pRecord;
}
