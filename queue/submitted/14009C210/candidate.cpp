#include <string.h>

#pragma pack(push, 1)
struct Record_14016E5B0
{
    char aUnk000[0x32];
    char szFile[0xAF - 0x32];                   // 0x32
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
    if (!nRecords || nId < 0 || nId >= nRecords)
        return false;
    Record_14016E5B0* pRecord = &pTables->pRecords[nId];
    if (g_0000000141C79046)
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
bool sub_000000014016E5B0(int nId);   // 0x000000014016E5B0
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
void sub_0000000140B4C850(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140B4C850
// iblis: differs this unit declares it on its own view of the same types

// The sound's record, following the alternate id in HD mode; null for an id out of range.
static __forceinline int SOUND_GetCount() { return g_0000000141D259F0->nRecords; }
static __forceinline Record_14016E5B0* SOUND_GetRecord(int nId) { return g_0000000141D259F0->pRecords + nId; }
static __forceinline Record_14016E5B0* SOUND_GetHeader(int nId, bool* pbAlternate, int nMode)
{
    if (pbAlternate)
        *pbAlternate = false;
    if (!SOUND_GetCount())
        return nullptr;
    if (nId < 0 || nId >= SOUND_GetCount())
        return nullptr;
    Record_14016E5B0* pRecord = SOUND_GetRecord(nId);
    if (nMode == 1 || (!g_0000000141C79046 && nMode != 2))
        return pRecord;
    if (pRecord->nAlternateId > 0 && pRecord->nAlternateId < SOUND_GetCount())
    {
        if (pbAlternate)
            *pbAlternate = true;
        return SOUND_GetRecord(pRecord->nAlternateId);
    }
    return pRecord;
}
// The engine's string helpers: both return the length the whole string needs.
static __forceinline size_t bcStrCopy(char* szDest, size_t nSize, const char* szSource)
{
    const size_t nLength = strlen(szSource);
    if (nSize > 0)
    {
        nSize--; const size_t nCopy = nLength < nSize ? nLength : nSize;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}
static __forceinline size_t bcStrAppend(char* szDest, size_t nSize, const char* szSource)
{
    const size_t nUsed = strlen(szDest);
    nSize = nSize > nUsed ? nSize - nUsed : 0;
    return nUsed + bcStrCopy(szDest + nUsed, nSize, szSource);
}

// Builds the sound's file path: the data root (local, HD global or global), "/MUSIC/" or "/SFX/", the record's file.
// 0x000000014009C210
void sub_000000014009C210(int nId, char* szPath, unsigned long long nSize)
{
    const Record_14016E5B0* const pRecord = SOUND_GetHeader(nId, nullptr, 0);
    if (sub_000000014016E540(nId))
        bcStrCopy(szPath, nSize, "data\\local");
    else if (g_0000000141C79046)
        bcStrCopy(szPath, nSize, "data/hd/global");
    else
        bcStrCopy(szPath, nSize, "data\\global");
    if (sub_000000014016E5B0(nId))
        bcStrAppend(szPath, nSize, "/MUSIC/");
    else
        bcStrAppend(szPath, nSize, "/SFX/");
    sub_0000000140B4BB80(szPath, nSize, pRecord->szFile);
    sub_0000000140B4C850(szPath, nSize, szPath);
}
