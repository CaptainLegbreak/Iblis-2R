#include <intrin.h>
// A node of an entry's key list.
struct KeyNode_14010DA40
{
    void* pKey;                         // 0x00
    KeyNode_14010DA40* pNext;           // 0x08
};

#pragma pack(push, 4)
struct Entry_140610610
{
    char pad00[0x04];
    int nRecord;                          // 0x04
    char pad08[0x24];
    KeyNode_14010DA40* pPlayback;         // 0x2C
    char pad34[0x08];
    int nState;                         // 0x3C
};
#pragma pack(pop)

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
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

namespace
{
// The verified id check, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001401ABE90
__declspec(noinline) bool sub_00000001401ABE90(int nId)
{
    _ReadWriteBarrier();   // non-original: hides that the check writes no memory, so the caller reloads the entry list after it as LTCG did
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
}

// The entry list and its count.
inline Entry_140610610** Entries_14010DA40()
{
    return g_0000000141E122A0;
}

inline unsigned long long EntryCount_14010DA40()
{
    return g_0000000141E122A8;
}

// Whether the entry's key list holds the key.
inline bool HasKey(Entry_140610610* pEntry, void* pKey)
{
    for (KeyNode_14010DA40* pNode = pEntry->pPlayback; pNode; pNode = pNode->pNext)
    {
        if (pNode->pKey == pKey)
            return true;
    }
    return false;
}

// Finds the first active entry, other than the one given, that holds the key (any entry when the key is null) and passes the id check.
// 0x000000014010DA40
Entry_140610610* sub_000000014010DA40(void* pKey, Entry_140610610* pExclude)
{
    unsigned long long nEntries = EntryCount_14010DA40();
    Entry_140610610** pEntry = Entries_14010DA40();
    Entry_140610610** pEnd = pEntry + nEntries;
    for (; pEntry != pEnd; ++pEntry)
    {
        Entry_140610610* pCurrent = *pEntry;
        if (pCurrent == pExclude || pCurrent->nState != 1)
            continue;
        if (pKey && !HasKey(pCurrent, pKey))
            continue;
        if (sub_00000001401ABE90(pCurrent->nRecord))
            break;
    }
    unsigned long long nCount = EntryCount_14010DA40();
    if (pEntry == Entries_14010DA40() + nCount)
        return 0;
    return *pEntry;
}
