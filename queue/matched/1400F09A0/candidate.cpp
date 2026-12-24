extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0xAF];
    unsigned char nFlags;                   // 0xAF
    char unk0xB0[0xBB - 0xB0];
    int nLinked;                            // 0xBB
    char unk0xBF[0xC7 - 0xBF];
    int nValue;                             // 0xC7
    char unk0xCB[0x138 - 0xCB];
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

inline Record_14009AA00* GetRecord_1400F09A0(DataTables_14009AA00* const& pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_14009AA00* pRecord = &pTables->pRecords[nIndex];
    if (g_0000000141C79046)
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

// 0x14009AA00 (returns the value at 0xC7 of record nIndex, taken from its linked record when linking is on),
// defined here as LTCG saw it: the caller keeps nIndex in r10 across it.
static __declspec(noinline) int sub_000000014009AA00(int nIndex)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return 0;

    Record_14009AA00* pRecord;
    if (nIndex >= 0 && nIndex < nRecords)
    {
        pRecord = &pTables->pRecords[nIndex];
        if (g_0000000141C79046)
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
    return pRecord->nValue;
}

// Returns whether the listed entry for pKey has record nIndex: its own record, that record's value, or the value
// of nIndex's linked record matching.
// 0x00000001400F0B30
static __declspec(noinline) bool sub_00000001400F0B30(void* pKey, int nIndex)
{
    // non-original: a compiler barrier in this copied-in body only; the original reads pKey again after the call, at 0x14010FDF1.
    _ReadWriteBarrier();
    if (!pKey)
        return false;
    Entry_1405A1630** pEnd = g_0000000141D23060 + g_0000000141D23068;
    Entry_1405A1630** pEntry = g_0000000141D23060;
    for (; pEntry != pEnd; ++pEntry)
    {
        if ((*pEntry)->pKey == pKey)
            break;
    }
    if (pEntry == pEnd)
        return false;
    int nOwn = (*pEntry)->nRecord;
    if (nOwn == nIndex)
        return true;
    int nValue = sub_000000014009AA00(nOwn);
    if (nValue == nIndex)
        return true;
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords || nIndex < 0 || nIndex >= nRecords)
        return false;
    int nLinked = pTables->pRecords[nIndex].nLinked;
    if (nLinked <= 0 || nLinked >= nRecords)
        return false;
    if (nValue != pTables->pRecords[nLinked].nValue)
        return false;
    return true;
}

void StopEntry(Entry_1405A1630* pEntry);   // 0x00000001400EE210

// Stops every listed entry whose record has flag 8 set, except those that stand for the record given or for record 0.
// 0x00000001400F09A0
void sub_00000001400F09A0(int nKeep)
{
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        Record_14009AA00* pRecord = GetRecord_1400F09A0(g_0000000141D259F0, pEntry->nRecord);
        if (pRecord && (pRecord->nFlags & 8) && !sub_00000001400F0B30(pEntry->pKey, nKeep) && !sub_00000001400F0B30(pEntry->pKey, 0))
            StopEntry(pEntry);
    }
}
