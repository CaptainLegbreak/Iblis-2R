#include "D2Assert.h"
#include <intrin.h>

struct Unit;
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

void sub_00000001403D4E70(Unit* p, int percentage);   // 0x00000001403D4E70
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

struct Record_1403D4F80
{
    char unk00[0x1C];
    int nValue;                         // 0x1C
};
struct D2DataTablesStrc
{
    char unk0000[0x1468];
    Record_1403D4F80* pRecords;         // 0x1468
    unsigned long long nRecords;        // 0x1470
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;      // 0x00
    void* pUnused;                      // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct PlayerData_1403D4F80
{
    char unk00[0x1A];
    unsigned char nFlags;               // 0x1A
};
struct Unit_1403D4F80
{
    int nType;                          // 0x000
    char unk004[0xC];
    PlayerData_1403D4F80* pPlayerData;  // 0x010
    char unk018[0xD8 - 0x18];
    Defaults_140377340* pDefaults;      // 0x0D8
    char unk0E0[0x1BD - 0xE0];
    unsigned char nVersion;             // 0x1BD
};

__forceinline Record_1403D4F80* GetRecord(D2DataTablesStrc* pTables, unsigned int nIndex)
{
    if (nIndex < pTables->nRecords)
        return &pTables->pRecords[nIndex];
    return nullptr;
}

__forceinline int GetRecordValue(unsigned char nVersion, int nIndex)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if (nIndex < (int)pTables->nRecords)
    {
        Record_1403D4F80* pRecord = GetRecord(pTables, nIndex);
        if (pRecord)
            return pRecord->nValue;
    }
    return 0;
}

// 0x00000001403D4F80
void sub_00000001403D4F80(Unit_1403D4F80* pUnit, void* pUnused, int bBonus)
{
    if (!pUnit || pUnit->nType != 1 || !pUnit->pDefaults)
        return;
    Style_140377340 tStyle = sub_0000000140377340(pUnit->pDefaults, (Unit_140377340*)pUnit);
    // Non-original compiler barrier: LTCG treated the call above as touching memory, so the type is read again below.
    _ReadWriteBarrier();
    if (tStyle.nFirst >= 3)
        return;
    unsigned char nVersion = pUnit->nVersion;
    if (!bBonus)
    {
        sub_00000001403D4E70((Unit*)pUnit, GetRecordValue(nVersion, tStyle.nFirst + 1));
        return;
    }
    int nValue;
    if (pUnit->nType == 1 && pUnit->pPlayerData && (pUnit->pPlayerData->nFlags & 4))
        nValue = GetRecordValue(nVersion, tStyle.nFirst + 4);
    else
        nValue = GetRecordValue(nVersion, tStyle.nFirst + 7);
    sub_00000001403D4E70((Unit*)pUnit, nValue);
    sub_0000000140254410((Unit*)pUnit, 0x4a, 0, 0);
}
