// Validates a chronicle entry's spawner; warns and accepts when the spawner is invalid.
struct DataTables_1400AB780
{
    char unk0x0000[0x15C0];
    char* pRecords;               // 0x15C0
    unsigned int nRecords;        // 0x15C8
};
extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
bool sub_00000001404C3AB0(unsigned short nId);   // 0x00000001404C3AB0
void sub_00000001407D03D0(const char* szLogName, const char* szFormat, ...);   // 0x00000001407D03D0

struct Entry_1402DE5A0
{
    unsigned int nId;             // 0x00
    unsigned char nType;          // 0x04
    char unk0x05;
    unsigned short nSpawner;      // 0x06
};

// 0x00000001402DE5A0
bool sub_00000001402DE5A0(Entry_1402DE5A0* pEntry)
{
    const unsigned char nType = pEntry->nType;
    if (nType == 2)
        return pEntry->nSpawner == 0 && sub_00000001404C3AB0((unsigned short)pEntry->nId);
    if (pEntry->nId >= g_0000000141E14C70->nRecords)
        return false;
    if (!(g_0000000141E14C70->pRecords + pEntry->nId * 0x1C0))
        return false;
    if (pEntry->nSpawner && sub_00000001404C3AB0(pEntry->nSpawner))
        return true;
    sub_00000001407D03D0("sValidateChronicalEntry", "WARN: Encountered chronical entry with invalid spawner, entryType=%u", nType);
    return true;
}
