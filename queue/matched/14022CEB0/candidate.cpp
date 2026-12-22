// Checks a stat's whole description group: walks the stat records from the last to the first and, for each one in
// the same group as pDesc, flags whether it is the given stat and checks that its described value (from the list,
// through 0x14022CDB0) equals the expected one. Returns 0 at the first mismatch or for a description with no group.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct StatRecord_14022CEB0
{
    char aUnk00[0x3A];
    unsigned short nGroup;                  // 0x3A
    char aUnk3C[0x144 - 0x3C];
};

struct D2DataTablesStrc_14022CEB0
{
    char unk0x00[0x1290];
    StatRecord_14022CEB0* pStatRecords;     // 0x1290
    unsigned long long nStatRecords;        // 0x1298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc_14022CEB0* pDataTables;   // 0x00
    void* pUnused;                             // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct ItemData{char pad[0x18];int flags;};
struct Unit{int type;char pad[0xc];ItemData* data;char tail[0x1a5];unsigned char version;};
struct Desc{char pad[0x14];unsigned char shift;char gap[0x3b];unsigned char operation,operationShift;unsigned short stat;};
struct Cache{int value;unsigned char valid;};

struct Record_1400F94C0;
struct StatList;
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pList, int nStatLayer, Record_1400F94C0* pRecord);   // 0x0000000140250EA0
int sub_000000014022CDB0(Unit* unit, int stat, int value, Desc* desc, Cache* cache, bool skipShift);   // 0x000000014022CDB0

__forceinline int GetStatCount_14022CEB0(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return (int)g_aDataTables[nVersion].pDataTables->nStatRecords;
}

__forceinline StatRecord_14022CEB0* GetStatRecord_14022CEB0(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc_14022CEB0* pTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pTables->nStatRecords)
            return &pTables->pStatRecords[nId];
    }
    return nullptr;
}

__forceinline int GetValue_14022CEB0(StatList* pList, uint8_t nVersion, int nStat)
{
    if (!pList)
        return 0;
    Record_1400F94C0* pStatRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pStatRecord)
        return 0;
    return sub_0000000140250EA0(pList, nStat << 16, pStatRecord);
}

// 0x000000014022CEB0
int sub_000000014022CEB0(Unit* pUnit, StatList* pList, int nStat, int nExpected, StatRecord_14022CEB0* pDesc, int* pIsStat)
{
    if (!pDesc->nGroup)
        return 0;

    uint8_t nVersion = pUnit ? pUnit->version : 0;
    for (int i = GetStatCount_14022CEB0(nVersion) - 1; i >= 0; --i)
    {
        StatRecord_14022CEB0* pRecord = GetStatRecord_14022CEB0(nVersion, i);
        if (!pRecord)
            return 0;
        if (pDesc->nGroup != pRecord->nGroup)
            continue;

        *pIsStat = i == nStat;
        int nValue = GetValue_14022CEB0(pList, nVersion, i);
        Cache tCache;
        tCache.valid = 0;
        if (nExpected != sub_000000014022CDB0(pUnit, i, nValue, (Desc*)pRecord, &tCache, false))
            return 0;
    }
    return 1;
}
