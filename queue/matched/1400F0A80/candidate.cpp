#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0xAF];
    unsigned char nFlags;                   // 0xAF
    char unk0xB0[0xBB - 0xB0];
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

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046

inline Record_14009AA00* GetRecord_1400F0A80(DataTables_14009AA00* pTables, int nIndex)
{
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

#pragma pack(push, 4)
struct Entry_1405A1630
{
    int n00;                                    // 0x00
    int nRecord;                                // 0x04
    int n08;                                    // 0x08
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068
void StopEntry(Entry_1405A1630* pEntry);   // 0x00000001400EE210

// Stops every listed entry whose record has flag 2 set.
// 0x00000001400F0A80
void sub_00000001400F0A80()
{
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        Record_14009AA00* pRecord = GetRecord_1400F0A80(g_0000000141D259F0, pEntry->nRecord);
        if (pRecord && (pRecord->nFlags & 2))
            StopEntry(pEntry);
    }
}
