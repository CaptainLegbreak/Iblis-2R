// Returns bit 1 of the record's flag byte for a valid id; with the remap switch on, a record's valid alternate id is used instead.

#pragma pack(push, 1)
struct Record_1401ABF00
{
    char aUnk000[0xAF];
    unsigned char nFlags;                       // 0xAF
    char aUnk0B0[0xBB - 0xB0];
    int nAlternateId;                           // 0xBB
    char aUnk0BF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_1400AB780
{
    char aUnk000[0x518];
    Record_1401ABF00* pRecords;                 // 0x518
    int nRecords;                               // 0x520
};

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A

// 0x00000001401ABE90
bool sub_00000001401ABE90(int nId)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (!nRecords || nId < 0 || nId >= nRecords)
        return false;
    Record_1401ABF00* pRecord = &pTables->pRecords[nId];
    if ((*(char*)&g_0000000141D6826A))
    {
        int nAlternateId = pRecord->nAlternateId;
        if (nAlternateId > 0 && nAlternateId < nRecords)
            pRecord = &pTables->pRecords[nAlternateId];
    }
    if (!pRecord)
        return false;
    return (pRecord->nFlags >> 1) & 1;
}
