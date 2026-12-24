#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0x9E];
    int nCategory;                          // 0x9E
    char unk0xA2[0xBB - 0xA2];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char unk0x00[0x4E0];
    Record_14009AA00* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

struct Scale_14009B9F0
{
    int nPad;                               // 0x00
    float fValue;                           // 0x04
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern void* g_0000000141D39CE0;   // 0x0000000141D39CE0
extern unsigned long long g_0000000141D39CE8;   // 0x0000000141D39CE8

inline Record_14009AA00* GetRecord_14009B9F0(int nIndex)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_14009AA00* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141C79046))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

// Returns the second scale of the record's category (taken from the linked record when linking is on), or of category 1 when it has none.
// 0x000000014009B9F0
float sub_000000014009B9F0(int nIndex)
{
    int nCategory = 1;
    Record_14009AA00* pRecord = GetRecord_14009B9F0(nIndex);
    if (pRecord)
    {
        int nValue = pRecord->nCategory;
        if (nValue >= 0 && (unsigned long long)nValue < g_0000000141D39CE8)
            nCategory = nValue;
    }
    return ((Scale_14009B9F0*)g_0000000141D39CE0)[nCategory].fValue;
}
