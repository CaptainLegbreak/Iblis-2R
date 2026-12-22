#include <intrin.h>
#include <string.h>

#pragma pack(push, 1)
struct Record_1401ABF00
{
    char aUnk000[0x32];
    char szFile[0xAF - 0x32];                   // 0x32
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
extern char g_0000000141D6826A;   // 0x0000000141D6826A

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
    if (g_0000000141D6826A)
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
bool sub_00000001401ABF00(int nId);   // 0x00000001401ABF00
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
void sub_0000000140BC6CC0(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140BC6CC0

// The sound's record, following the alternate id in HD mode; null for an id out of range.
inline Record_1401ABF00* GetRecord_1400ACF90(int nId, char bHD)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (!nRecords || nId < 0 || nId >= nRecords)
        return nullptr;
    Record_1401ABF00* pRecord = &pTables->pRecords[nId];
    if (bHD)
    {
        int nAlternateId = pRecord->nAlternateId;
        if (nAlternateId > 0 && nAlternateId < nRecords)
            pRecord = &pTables->pRecords[nAlternateId];
    }
    return pRecord;
}

// Copies at most nSize - 1 characters and terminates.
inline void Copy_1400ACF90(char* szDest, unsigned long long nSize, const char* szSource, unsigned long long nLength)
{
    unsigned long long n = nSize - 1;
    if (n > nLength)
        n = nLength;
    memcpy(szDest, szSource, n);
    szDest[n] = 0;
}

// Builds the sound's file path: the data root (local, HD global or global), "/MUSIC/" or "/SFX/", the record's file.
// 0x00000001400ACF90
void sub_00000001400ACF90(int nId, char* szPath, unsigned long long nSize)
{
    char bHD = g_0000000141D6826A;
    Record_1401ABF00* pRecord = GetRecord_1400ACF90(nId, bHD);
    bool bLocal = sub_00000001401ABE90(nId);
    if (nSize)
    {
        if (bLocal)
            Copy_1400ACF90(szPath, nSize, "data\\local", 10);
        else if (bHD)
            Copy_1400ACF90(szPath, nSize, "data/hd/global", 14);
        else
            Copy_1400ACF90(szPath, nSize, "data\\global", 11);
    }
    bool bMusic = sub_00000001401ABF00(nId);
    unsigned long long nUsed = strlen(szPath);
    char* szEnd = szPath + nUsed;
    unsigned long long nLeft = nSize - nUsed;
    if (bMusic)
    {
        if (nSize <= nUsed)
            nLeft = 0;
        if (nLeft)
            Copy_1400ACF90(szEnd, nLeft, "/MUSIC/", 7);
    }
    else
    {
        if (nSize <= nUsed)
            nLeft = 0;
        if (nLeft)
            Copy_1400ACF90(szEnd, nLeft, "/SFX/", 5);
    }
    sub_0000000140BC5F20(szPath, nSize, pRecord->szFile);
    sub_0000000140BC6CC0(szPath, nSize, szPath);
}
