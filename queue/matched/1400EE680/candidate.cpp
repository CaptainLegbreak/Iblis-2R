#include <intrin.h>
// A node of an entry's key list.
struct KeyNode_1400EE680
{
    void* pKey;                         // 0x00
    KeyNode_1400EE680* pNext;           // 0x08
};

#pragma pack(push, 4)
struct Entry_1405A1630
{
    char pad00[0x04];
    int nRecord;                          // 0x04
    char pad08[0x24];
    KeyNode_1400EE680* pPlayback;         // 0x2C
    char pad34[0x08];
    int nState;                         // 0x3C
};
#pragma pack(pop)

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068
#pragma pack(push, 1)
struct Record_14016E5B0
{
    char aUnk000[0xAF];
    unsigned char nFlags;                       // 0xAF
    char aUnk0B0[0xBB - 0xB0];
    int nAlternateId;                           // 0xBB
    char aUnk0BF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char aUnk000[0x4E0];
    Record_14016E5B0* pRecords;                 // 0x4E0
    int nRecords;                               // 0x4E8
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046

namespace
{
// The verified id check, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x000000014016E540
__declspec(noinline) bool sub_000000014016E540(int nId)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    pTables->nRecords = nRecords;   // non-original: written back as it was read (no code is left of it), so that the caller reads its list again after the call, as the original does
    if (!nRecords || nId < 0 || nId >= nRecords)
        return false;
    Record_14016E5B0* pRecord = &pTables->pRecords[nId];
    if ((*(char*)&g_0000000141C79046))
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
inline Entry_1405A1630** Entries_1400EE680()
{
    return g_0000000141D23060;
}

inline unsigned long long EntryCount_1400EE680()
{
    return g_0000000141D23068;
}

// Whether the entry's key list holds the key.
inline bool HasKey(Entry_1405A1630* pEntry, void* pKey)
{
    for (KeyNode_1400EE680* pNode = pEntry->pPlayback; pNode; pNode = pNode->pNext)
    {
        if (pNode->pKey == pKey)
            return true;
    }
    return false;
}

// Finds the first active entry, other than the one given, that holds the key (any entry when the key is null) and passes the id check.
// 0x00000001400EE680
Entry_1405A1630* sub_00000001400EE680(void* pKey, Entry_1405A1630* pExclude)
{
    unsigned long long nEntries = EntryCount_1400EE680();
    Entry_1405A1630** pEntry = Entries_1400EE680();
    Entry_1405A1630** pEnd = pEntry + nEntries;
    for (; pEntry != pEnd; ++pEntry)
    {
        Entry_1405A1630* pCurrent = *pEntry;
        if (pCurrent == pExclude || pCurrent->nState != 1)
            continue;
        if (pKey && !HasKey(pCurrent, pKey))
            continue;
        if (sub_000000014016E540(pCurrent->nRecord))
            break;
    }
    unsigned long long nCount = EntryCount_1400EE680();
    if (pEntry == Entries_1400EE680() + nCount)
        return 0;
    return *pEntry;
}
