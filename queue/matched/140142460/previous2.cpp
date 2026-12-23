#include "D2Assert.h"

struct SoundNode_140142370
{
    void* pSound;                               // 0x00
    SoundNode_140142370* pNext;                 // 0x08
};
struct Unit_0000000140130B20
{
    char pad00[0xC0];
    SoundNode_140142370* pSounds;               // 0xC0
};
struct Record_140142370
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

struct Record_140140E60;
int sub_0000000140140E60(Record_140140E60* pUnit);   // 0x0000000140140E60
Record_140142370* sub_0000000140140F20(Unit_0000000140130B20* pUnit);   // 0x0000000140140F20
#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0xBB];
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

#pragma pack(push, 4)
struct Entry_140610610
{
    char unk0x00[0x04];
    int nIndex;                             // 0x04
    char unk0x08[0x04];
    void* pKey;                             // 0x0C
};
#pragma pack(pop)

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
// iblis: differs this caller reads the entry's index at 0x04 as well as its key
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
extern bool g_0000000141D6826A;   // 0x0000000141D6826A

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
        if ((*(char*)&g_0000000141D6826A))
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
// 0x000000014010FEE0, defined here as LTCG saw it: the caller keeps its position in r11 across it.
static __declspec(noinline) bool sub_000000014010FEE0(void* pKey, int nIndex)
{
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
    int nOwn = (*pEntry)->nIndex;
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

struct Unit_14010D840;
void sub_000000014010D840(void*, Unit_14010D840*, int);   // 0x000000014010D840

// For a player unit with a record: ends each sound it plays that is one of the record's eleven sounds.
// 0x0000000140142460
void sub_0000000140142460(Unit_0000000140130B20* pUnit)
{
    if (sub_0000000140140E60(reinterpret_cast<Record_140140E60*>(pUnit)) != 1)
        return;
    Record_140142370* pRecord = sub_0000000140140F20(pUnit);
    if (!pRecord)
        return;
    D2_ASSERT(pUnit);
    SoundNode_140142370* pNode = pUnit->pSounds;
    while (pNode)
    {
        SoundNode_140142370* pNext = pNode->pNext;
        void* pSound = pNode->pSound;
        int aSounds[] =
        {
            pRecord->nSound04, pRecord->nSound1C, pRecord->nSound34, pRecord->nSound,
            pRecord->aSounds[0], pRecord->aSounds[1], pRecord->aSounds[2], pRecord->aSounds[3],
            pRecord->aOthers[0], pRecord->aOthers[1], pRecord->aOthers[2]
        };
        for (int nSound : aSounds)
        {
            if (sub_000000014010FEE0(pSound, nSound))
            {
                sub_000000014010D840(pSound, reinterpret_cast<Unit_14010D840*>(pUnit), 1);
                break;
            }
        }
        pNode = pNext;
    }
}
