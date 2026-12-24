// Returns bit 1 of the record's flag byte for a valid id; with the remap switch on, a record's valid alternate id is used instead.

#pragma pack(push, 1)
struct Record_14016E5B0
{
    char aUnk000[0xAF];
    unsigned char nFlags;                       // 0xAF
    char aUnk0B0[0xBB - 0xB0];
    int nAlternateId;                           // 0xBB
    char aUnk0BF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char aUnk000[0x4E0];
    Record_14016E5B0* pRecords;                 // 0x518
    int nRecords;                               // 0x520
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046

// 0x000000014016E540
bool sub_000000014016E540(int nId)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords || nId < 0 || nId >= nRecords)
        return false;
    Record_14016E5B0* pRecord = &pTables->pRecords[nId];
    if ((*(char*)&g_0000000141C79046))
    {
        int nAlternateId = pRecord->nAlternateId;
        if (nAlternateId > 0 && nAlternateId < nRecords)
            pRecord = &pTables->pRecords[nAlternateId];
    }
    if (!pRecord)
        return false;
    return (pRecord->nFlags >> 1) & 1;
}
