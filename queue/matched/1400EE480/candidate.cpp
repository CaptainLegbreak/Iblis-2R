#include "D2Assert.h"

#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0xB0];
    unsigned char bB0_0 : 4;                // 0xB0
    unsigned char bLoops : 1;               // 0xB0
    char unk0xB1[0xBB - 0xB1];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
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

inline Record_14009AA00* GetRecord(DataTables_14009AA00* pTables, int nIndex)
{
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_14009AA00* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141C79046))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

struct List_1405DBB60
{
    void* pHead;                            // 0x00
};
void sub_00000001405DBB60(List_1405DBB60* pList, void* pKey);   // 0x00000001405DBB60

struct Playback_14011CF50;
#pragma pack(push, 1)
struct Entry_1405A1630
{
    int n00;                                // 0x00
    int nRecord;                            // 0x04
    int n08;                                // 0x08
    void* pKey;                             // 0x0C
    char aUnk14[0x2C - 0x14];
    Playback_14011CF50* pPlayback;          // 0x2C
    char aUnk34[0x56 - 0x34];
    int n56;                                // 0x56
    int n5A;                                // 0x5A
    int n5E;                                // 0x5E
};
#pragma pack(pop)
extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068
void StopEntry(Entry_1405A1630* pEntry);   // 0x00000001400EE210

struct Unit_1400EE480
{
    char aUnk00[0xC0];
    List_1405DBB60 tKeys;                   // 0xC0
};

// iblis: differs the list of who still plays the entry; its head is what 0x14011CF50 reads as the playback

// Takes a unit off the entry with the key, and stops the entry when that was its last owner (unless the entry has to
// play out).
// 0x00000001400EE480
void sub_00000001400EE480(void* pKey, Unit_1400EE480* pUnit, int bForce)
{
    D2_ASSERT(pKey && pUnit);
    sub_00000001405DBB60(&pUnit->tKeys, pKey);
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        if (pEntry->pKey != pKey)
            continue;
        int bPlaysOut = 0;
        Record_14009AA00* pRecord = GetRecord(g_0000000141D259F0, pEntry->nRecord);
        sub_00000001405DBB60((List_1405DBB60*)&pEntry->pPlayback, pUnit);
        if (!pRecord->bLoops || (pEntry->n56 && !pEntry->n5E))
            bPlaysOut = 1;
        if (!pEntry->pPlayback && (bForce || !bPlaysOut))
            StopEntry(pEntry);
        return;
    }
}
