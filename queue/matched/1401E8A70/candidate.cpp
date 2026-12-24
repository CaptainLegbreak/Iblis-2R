// Checks a stat's whole description group: walks the stat records from the last to the first and, for each one in
// the same group as pDesc, flags whether it is the given stat and checks that its described value (from the list,
// through 0x1401E8970) equals the expected one. Returns 0 at the first mismatch or for a description with no group.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct StatRecord_1401E8A70
{
    char aUnk00[0x3A];
    unsigned short nGroup;                  // 0x3A
    char aUnk3C[0x144 - 0x3C];
};

struct D2DataTablesStrc_1401E8A70
{
    char unk0x00[0x1258];
    StatRecord_1401E8A70* pStatRecords;     // 0x1290
    unsigned long long nStatRecords;        // 0x1298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc_1401E8A70* pDataTables;   // 0x00
    void* pUnused;                             // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct ItemData{char pad[0x18];int flags;};
struct Unit{int type;char pad[0xc];ItemData* data;char tail[0x1a5];unsigned char version;};
struct Desc{char pad[0x14];unsigned char shift;char gap[0x3b];unsigned char operation,operationShift;unsigned short stat;};
struct Cache{int value;unsigned char valid;};

struct Record_1400DD5D0;
struct StatList;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pList, int nStatLayer, Record_1400DD5D0* pRecord);   // 0x000000014020BB00
int sub_00000001401E8970(Unit* unit, int stat, int value, Desc* desc, Cache* cache, bool skipShift);   // 0x00000001401E8970

__forceinline int GetStatCount_1401E8A70(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (int)g_aDataTables[nVersion].pDataTables->nStatRecords;
}

__forceinline StatRecord_1401E8A70* GetStatRecord_1401E8A70(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc_1401E8A70* pTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pTables->nStatRecords)
            return &pTables->pStatRecords[nId];
    }
    return nullptr;
}

__forceinline int GetValue_1401E8A70(StatList* pList, uint8_t nVersion, int nStat)
{
    if (!pList)
        return 0;
    Record_1400DD5D0* pStatRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pStatRecord)
        return 0;
    return sub_000000014020BB00(pList, nStat << 16, pStatRecord);
}

// 0x00000001401E8A70
int sub_00000001401E8A70(Unit* pUnit, StatList* pList, int nStat, int nExpected, StatRecord_1401E8A70* pDesc, int* pIsStat)
{
    if (!pDesc->nGroup)
        return 0;

    uint8_t nVersion = pUnit ? pUnit->version : 0;
    for (int i = GetStatCount_1401E8A70(nVersion) - 1; i >= 0; --i)
    {
        StatRecord_1401E8A70* pRecord = GetStatRecord_1401E8A70(nVersion, i);
        if (!pRecord)
            return 0;
        if (pDesc->nGroup != pRecord->nGroup)
            continue;

        *pIsStat = i == nStat;
        int nValue = GetValue_1401E8A70(pList, nVersion, i);
        Cache tCache;
        tCache.valid = 0;
        if (nExpected != sub_00000001401E8970(pUnit, i, nValue, (Desc*)pRecord, &tCache, false))
            return 0;
    }
    return 1;
}
