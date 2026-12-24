extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#pragma pack(push, 1)
struct Record_1400AB780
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

struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A

inline Record_1400AB780* GetRecord_14010FD50(DataTables_1400AB780* const& pTables, int nIndex)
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

// 0x1400AB780 (returns the value at 0xC7 of record nIndex, taken from its linked record when linking is on),
// defined here as LTCG saw it: the caller keeps nIndex in r10 across it.
static __declspec(noinline) int sub_00000001400AB780(int nIndex)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return 0;

    Record_1400AB780* pRecord;
    if (nIndex >= 0 && nIndex < nRecords)
    {
        pRecord = &pTables->pRecords[nIndex];
        if (g_0000000141D6826A)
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
// 0x000000014010FEE0
static __declspec(noinline) bool sub_000000014010FEE0(void* pKey, int nIndex)
{
    // non-original: a compiler barrier in this copied-in body only; the original reads pKey again after the call, at 0x14010FDF1.
    _ReadWriteBarrier();
    if (!pKey)
        return false;
    Entry_140610610** pEnd = g_0000000141E122A0 + g_0000000141E122A8;
    Entry_140610610** pEntry = g_0000000141E122A0;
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
    int nValue = sub_00000001400AB780(nOwn);
    if (nValue == nIndex)
        return true;
    DataTables_1400AB780* pTables = g_0000000141E14C70;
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

void StopEntry(Entry_140610610* pEntry);   // 0x000000014010D5D0

// Stops every listed entry whose record has flag 8 set, except those that stand for the record given or for record 0.
// 0x000000014010FD50
void sub_000000014010FD50(int nKeep)
{
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        Record_1400AB780* pRecord = GetRecord_14010FD50(g_0000000141E14C70, pEntry->nRecord);
        if (pRecord && (pRecord->nFlags & 8) && !sub_000000014010FEE0(pEntry->pKey, nKeep) && !sub_000000014010FEE0(pEntry->pKey, 0))
            StopEntry(pEntry);
    }
}
