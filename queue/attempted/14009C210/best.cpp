#include <intrin.h>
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
    char aUnk000[0x518];
    Record_14016E5B0* pRecords;                 // 0x518
    int nRecords;                               // 0x520
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern char g_0000000141C79046;   // 0x0000000141C79046

namespace
{
// The verified id check, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x000000014016E540
__declspec(noinline) bool sub_000000014016E540(int nId)
{
    _ReadWriteBarrier();   // non-original: hides that the check writes no memory, so the caller reloads the entry list after it as LTCG did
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

// The sound's record, following the alternate id in HD mode; null for an id out of range.
inline Record_14016E5B0* GetRecord_14009C210(int nId, char bHD)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords || nId < 0 || nId >= nRecords)
        return nullptr;
    Record_14016E5B0* pRecord = &pTables->pRecords[nId];
    if (bHD)
    {
        int nAlternateId = pRecord->nAlternateId;
        if (nAlternateId > 0 && nAlternateId < nRecords)
            pRecord = &pTables->pRecords[nAlternateId];
    }
    return pRecord;
}

// Copies at most nSize - 1 characters and terminates.
inline void Copy_14009C210(char* szDest, unsigned long long nSize, const char* szSource, unsigned long long nLength)
{
    unsigned long long n = nSize - 1;
    if (n > nLength)
        n = nLength;
    memcpy(szDest, szSource, n);
    szDest[n] = 0;
}

// Builds the sound's file path: the data root (local, HD global or global), "/MUSIC/" or "/SFX/", the record's file.
// 0x000000014009C210
void sub_000000014009C210(int nId, char* szPath, unsigned long long nSize)
{
    char bHD = g_0000000141C79046;
    Record_14016E5B0* pRecord = GetRecord_14009C210(nId, bHD);
    bool bLocal = sub_000000014016E540(nId);
    if (nSize)
    {
        if (bLocal)
            Copy_14009C210(szPath, nSize, "data\\local", 10);
        else if (bHD)
            Copy_14009C210(szPath, nSize, "data/hd/global", 14);
        else
            Copy_14009C210(szPath, nSize, "data\\global", 11);
    }
    bool bMusic = sub_000000014016E5B0(nId);
    unsigned long long nUsed = strlen(szPath);
    char* szEnd = szPath + nUsed;
    unsigned long long nLeft = nSize - nUsed;
    if (bMusic)
    {
        if (nSize <= nUsed)
            nLeft = 0;
        if (nLeft)
            Copy_14009C210(szEnd, nLeft, "/MUSIC/", 7);
    }
    else
    {
        if (nSize <= nUsed)
            nLeft = 0;
        if (nLeft)
            Copy_14009C210(szEnd, nLeft, "/SFX/", 5);
    }
    sub_0000000140B4BB80(szPath, nSize, pRecord->szFile);
    sub_0000000140B4C850(szPath, nSize, szPath);
}
