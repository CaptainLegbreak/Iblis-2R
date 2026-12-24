// 0x00000001400EEAE0  0.5 when a level (or the record it links to) is of kind 0xCA and the current entry's flag is
// set, 0 for kind-4 levels; otherwise 0.5 when the player and the unit pass check 2 of sub_14023BF10
#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0x9E];
    int nCategory;                              // 0x9E
    char unk0xA2[0xBB - 0xA2];
    int nLinked;                            // 0xBB
    char unk0xBF[0xC7 - 0xBF];
    int nValue;                             // 0xC7
    char unk0xCB[0x138 - 0xCB];
};
#pragma pack(pop)

struct Entry_1400EEAE0
{
    char unk0x00[0x38];
    bool bEnabled;                          // 0x38
    char unk0x39[0xC0 - 0x39];
};

struct DataTables_14009AA00
{
    char unk0x00[0x4E0];
    Record_14009AA00* pRecords;             // 0x518
    int nRecords;                           // 0x520
    char unk0x524[0x538 - 0x524];
    Entry_1400EEAE0* pEntries;              // 0x538
    int nEntries;                           // 0x540
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern bool g_0000000141D2591C; // 0x0000000141D2591C
extern Entry_1400EEAE0 g_0000000141DEBE90; // 0x0000000141DEBE90
extern int g_PlayerIndex; // 0x0000000141DD2314

struct Unit;
Unit* sub_000000014006B290(int); // 0x000000014006B290
int sub_000000014023BF10(Unit*, Unit*, int); // 0x000000014023BF10
int sub_000000014009AD10();   // 0x000000014009AD10

inline Record_14009AA00* GetRecord_1400EEAE0(int nIndex)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    Record_14009AA00* pRecord;
    if (nIndex >= 0 && nIndex < nRecords)
    {
        pRecord = &pTables->pRecords[nIndex];
        if ((*(char*)&g_0000000141C79046))
        {
            int nLinked = pRecord->nLinked;
            if (nLinked > 0 && nLinked < nRecords)
                pRecord = &pTables->pRecords[nLinked];
        }
    }
    else
    {
        pRecord = nullptr;
    }
    return pRecord;
}

inline Entry_1400EEAE0* GetEntry_1400EEAE0(int nIndex)
{
    if (g_0000000141D2591C)
        return &g_0000000141DEBE90;
    if (nIndex < 0 || nIndex >= g_0000000141D259F0->nEntries)
        return nullptr;
    return &g_0000000141D259F0->pEntries[nIndex];
}

// 0x00000001400EEAE0
float sub_00000001400EEAE0(Unit* pUnit, int nLevel)
{
    Record_14009AA00* pRecord = GetRecord_1400EEAE0(nLevel);
    if (pRecord)
    {
        if (pRecord->nCategory == 4)
            return 0.0f;
        if (pRecord->nValue == 0xCA)
        {
            Entry_1400EEAE0* pEntry = GetEntry_1400EEAE0(sub_000000014009AD10());
            if (pEntry && pEntry->bEnabled)
                return 0.5f;
            return 0.0f;
        }
    }
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer && sub_000000014023BF10(pPlayer, pUnit, 2))
        return 0.5f;
    return 0.0f;
}
