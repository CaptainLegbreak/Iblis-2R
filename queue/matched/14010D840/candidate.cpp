#include "D2Assert.h"

#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0xB0];
    unsigned char bB0_0 : 4;                // 0xB0
    unsigned char bLoops : 1;               // 0xB0
    char unk0xB1[0xBB - 0xB1];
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
extern bool g_0000000141D6826A;   // 0x0000000141D6826A

inline Record_1400AB780* GetRecord(DataTables_1400AB780* pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_1400AB780* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141D6826A))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

struct List_14064B310
{
    void* pHead;                            // 0x00
};
void sub_000000014064B310(List_14064B310* pList, void* pKey);   // 0x000000014064B310

struct Playback_140142370;
#pragma pack(push, 1)
struct Entry_140610610
{
    int n00;                                // 0x00
    int nRecord;                            // 0x04
    int n08;                                // 0x08
    void* pKey;                             // 0x0C
    char aUnk14[0x2C - 0x14];
    Playback_140142370* pPlayback;          // 0x2C
    char aUnk34[0x56 - 0x34];
    int n56;                                // 0x56
    int n5A;                                // 0x5A
    int n5E;                                // 0x5E
};
#pragma pack(pop)
extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
void StopEntry(Entry_140610610* pEntry);   // 0x000000014010D5D0

struct Unit_14010D840
{
    char aUnk00[0xC0];
    List_14064B310 tKeys;                   // 0xC0
};

// iblis: differs the list of who still plays the entry; its head is what 0x140142370 reads as the playback

// Takes a unit off the entry with the key, and stops the entry when that was its last owner (unless the entry has to
// play out).
// 0x000000014010D840
void sub_000000014010D840(void* pKey, Unit_14010D840* pUnit, int bForce)
{
    D2_ASSERT(pKey && pUnit);
    sub_000000014064B310(&pUnit->tKeys, pKey);
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        if (pEntry->pKey != pKey)
            continue;
        int bPlaysOut = 0;
        Record_1400AB780* pRecord = GetRecord(g_0000000141E14C70, pEntry->nRecord);
        sub_000000014064B310((List_14064B310*)&pEntry->pPlayback, pUnit);
        if (!pRecord->bLoops || (pEntry->n56 && !pEntry->n5E))
            bPlaysOut = 1;
        if (!pEntry->pPlayback && (bForce || !bPlaysOut))
            StopEntry(pEntry);
        return;
    }
}
