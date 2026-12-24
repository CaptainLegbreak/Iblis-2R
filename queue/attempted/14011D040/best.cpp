#include "D2Assert.h"

struct SoundNode_14011CF50
{
    void* pSound;                               // 0x00
    SoundNode_14011CF50* pNext;                 // 0x08
};
struct Unit_000000014010F610
{
    char pad00[0xC0];
    SoundNode_14011CF50* pSounds;               // 0xC0
};
struct Record_14011CF50
{
    char pad00[4];
    int nSound04;                               // 0x04
    char pad08[0x1C - 0x08];
    int nSound1C;                               // 0x1C
    char pad20[0x34 - 0x20];
    int nSound34;                               // 0x34
    char pad38[0x44 - 0x38];
    int aSounds[4];                             // 0x44
    char pad54[0x68 - 0x54];
    int nSound;                                 // 0x68
    char pad6C[4];
    int aOthers[3];                             // 0x70
};

struct Record_14011BA40;
int sub_000000014011BA40(Record_14011BA40* pUnit);   // 0x000000014011BA40
Record_14011CF50* sub_000000014011BB00(Unit_000000014010F610* pUnit);   // 0x000000014011BB00
#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0xBB];
    int nLinked;                            // 0xBB
    char unk0xBF[0xC7 - 0xBF];
    int nValue;                             // 0xC7
    char unk0xCB[0x138 - 0xCB];
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char unk0x00[0x518];
    Record_14009AA00* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

#pragma pack(push, 4)
struct Entry_1405A1630
{
    char unk0x00[0x04];
    int nIndex;                             // 0x04
    char unk0x08[0x04];
    void* pKey;                             // 0x0C
};
#pragma pack(pop)

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068
extern bool g_0000000141C79046;   // 0x0000000141C79046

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
        if ((*(char*)&g_0000000141C79046))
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
// 0x00000001400F0B30, defined here as LTCG saw it: the caller keeps its position in r11 across it.
static __declspec(noinline) bool sub_00000001400F0B30(void* pKey, int nIndex)
{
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
    int nOwn = (*pEntry)->nIndex;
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

struct Unit_1400EE480;
void sub_00000001400EE480(void*, Unit_1400EE480*, int);   // 0x00000001400EE480

// For a player unit with a record: ends each sound it plays that is one of the record's eleven sounds.
// 0x000000014011D040
void sub_000000014011D040(Unit_000000014010F610* pUnit)
{
    if (sub_000000014011BA40(reinterpret_cast<Record_14011BA40*>(pUnit)) != 1)
        return;
    Record_14011CF50* pRecord = sub_000000014011BB00(pUnit);
    if (!pRecord)
        return;
    D2_ASSERT(pUnit);
    SoundNode_14011CF50* pNode = pUnit->pSounds;
    while (pNode)
    {
        SoundNode_14011CF50* pNext = pNode->pNext;
        void* pSound = pNode->pSound;
        int aSounds[] =
        {
            pRecord->nSound04, pRecord->nSound1C, pRecord->nSound34, pRecord->nSound,
            pRecord->aSounds[0], pRecord->aSounds[1], pRecord->aSounds[2], pRecord->aSounds[3],
            pRecord->aOthers[0], pRecord->aOthers[1], pRecord->aOthers[2]
        };
        for (int nSound : aSounds)
        {
            if (sub_00000001400F0B30(pSound, nSound))
            {
                sub_00000001400EE480(pSound, reinterpret_cast<Unit_1400EE480*>(pUnit), 1);
                break;
            }
        }
        pNode = pNext;
    }
}
