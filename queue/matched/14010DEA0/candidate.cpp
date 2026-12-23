// 0x000000014010DEA0  0.5 when a level (or the record it links to) is of kind 0xCA and the current entry's flag is
// set, 0 for kind-4 levels; otherwise 0.5 when the player and the unit pass check 2 of sub_140282EB0
#pragma pack(push, 1)
struct Record_1400AB780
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

struct Entry_14010DEA0
{
    char unk0x00[0x38];
    bool bEnabled;                          // 0x38
    char unk0x39[0xC0 - 0x39];
};

struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
    char unk0x524[0x538 - 0x524];
    Entry_14010DEA0* pEntries;              // 0x538
    int nEntries;                           // 0x540
};

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
extern bool g_0000000141E14B9C; // 0x0000000141E14B9C
extern Entry_14010DEA0 g_0000000141EDB120; // 0x0000000141EDB120
extern int g_PlayerIndex; // 0x0000000141EBE5EC

struct Unit;
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
int sub_0000000140282EB0(Unit*, Unit*, int); // 0x0000000140282EB0
int sub_00000001400ABA90();   // 0x00000001400ABA90

inline Record_1400AB780* GetRecord_14010DEA0(int nIndex)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    Record_1400AB780* pRecord;
    if (nIndex >= 0 && nIndex < nRecords)
    {
        pRecord = &pTables->pRecords[nIndex];
        if ((*(char*)&g_0000000141D6826A))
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

inline Entry_14010DEA0* GetEntry_14010DEA0(int nIndex)
{
    if (g_0000000141E14B9C)
        return &g_0000000141EDB120;
    if (nIndex < 0 || nIndex >= g_0000000141E14C70->nEntries)
        return nullptr;
    return &g_0000000141E14C70->pEntries[nIndex];
}

// 0x000000014010DEA0
float sub_000000014010DEA0(Unit* pUnit, int nLevel)
{
    Record_1400AB780* pRecord = GetRecord_14010DEA0(nLevel);
    if (pRecord)
    {
        if (pRecord->nCategory == 4)
            return 0.0f;
        if (pRecord->nValue == 0xCA)
        {
            Entry_14010DEA0* pEntry = GetEntry_14010DEA0(sub_00000001400ABA90());
            if (pEntry && pEntry->bEnabled)
                return 0.5f;
            return 0.0f;
        }
    }
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer && sub_0000000140282EB0(pPlayer, pUnit, 2))
        return 0.5f;
    return 0.0f;
}
