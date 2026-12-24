#pragma pack(push, 2)
struct Record_000000014048D4C0
{
    char unk0x00[0x18];
    unsigned int nFlags;                    // 0x18
    char unk0x1C[0x82 - 0x1C];
};
#pragma pack(pop)

struct Holder_000000014048D4C0
{
    Record_000000014048D4C0* pRecord;       // 0x00
};

struct Writer_000000014048D4C0
{
    void* pUnknown;                         // 0x00
    Holder_000000014048D4C0* pHolder;       // 0x08

    bool Store(Record_000000014048D4C0* pRecord);
};

// Marks the record (flag 0x20) and copies it into the holder's record.
// 0x000000014048D4C0
bool Writer_000000014048D4C0::Store(Record_000000014048D4C0* pRecord)
{
    pRecord->nFlags |= 0x20;
    *pHolder->pRecord = *pRecord;
    return true;
}
