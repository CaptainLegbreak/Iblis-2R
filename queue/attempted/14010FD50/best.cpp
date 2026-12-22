#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0xAF];
    unsigned char nFlags;                   // 0xAF
    char unk0xB0[0xBB - 0xB0];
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

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern char g_0000000141D6826A;   // 0x0000000141D6826A

inline Record_1400AB780* GetRecord_14010FD50(DataTables_1400AB780* pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_1400AB780* pRecord = &pTables->pRecords[nIndex];
    if (g_0000000141D6826A)
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

#pragma pack(push, 4)
struct Entry_140610610
{
    int n00;                                    // 0x00
    int nRecord;                                // 0x04
    int n08;                                    // 0x08
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
void StopEntry(Entry_140610610* pEntry);   // 0x000000014010D5D0
bool sub_000000014010FEE0(void* pKey, int nIndex);   // 0x000000014010FEE0

// Stops every listed entry whose record has flag 8 set, unless its key has record nIndex or record 0.
// 0x000000014010FD50
void sub_000000014010FD50(int nIndex)
{
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        Record_1400AB780* pRecord = GetRecord_14010FD50(g_0000000141E14C70, pEntry->nRecord);
        if (pRecord && (pRecord->nFlags & 8) && !sub_000000014010FEE0(pEntry->pKey, nIndex) && !sub_000000014010FEE0(pEntry->pKey, 0))
            StopEntry(pEntry);
    }
}
