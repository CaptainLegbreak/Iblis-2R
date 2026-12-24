// True when the record the source hands back carries this object's id.

struct IdRecord
{
    char unk0x00[0x10];         // 0x00
    long long nId;              // 0x10
};

struct IdRecordSource
{
    virtual void Slot0();
    virtual IdRecord* GetRecord();
};

struct IdHolder
{
    char unk0x00[0x24];         // 0x00
    int nId;                    // 0x24
};

// 0x000000014076D290
bool sub_000000014076D290(IdHolder* pHolder, IdRecordSource* pSource)
{
    IdRecord* pRecord = pSource->GetRecord();
    return pRecord && pRecord->nId == pHolder->nId;
}
