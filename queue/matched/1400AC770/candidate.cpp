#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0x9E];
    int nCategory;                          // 0x9E
    char unk0xA2[0xBB - 0xA2];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

struct Scale_1400AC770
{
    int nPad;                               // 0x00
    float fValue;                           // 0x04
};

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
extern void* g_0000000141E28F60;   // 0x0000000141E28F60
extern unsigned long long g_0000000141E28F68;   // 0x0000000141E28F68

inline Record_1400AB780* GetRecord_1400AC770(int nIndex)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_1400AB780* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141D6826A))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

// Returns the second scale of the record's category (taken from the linked record when linking is on), or of category 1 when it has none.
// 0x00000001400AC770
float sub_00000001400AC770(int nIndex)
{
    int nCategory = 1;
    Record_1400AB780* pRecord = GetRecord_1400AC770(nIndex);
    if (pRecord)
    {
        int nValue = pRecord->nCategory;
        if (nValue >= 0 && (unsigned long long)nValue < g_0000000141E28F68)
            nCategory = nValue;
    }
    return ((Scale_1400AC770*)g_0000000141E28F60)[nCategory].fValue;
}
