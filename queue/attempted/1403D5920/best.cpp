#include "D2Assert.h"
#include <stdint.h>

struct Defaults_140377340
{
    char pad0[0x106];
    unsigned char nVersion;  // 0x106
};
struct Unit_140377340;
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};
Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit);   // 0x0000000140377340
struct Unit;
void sub_00000001403D4E70(Unit* p, int percentage);   // 0x00000001403D4E70
struct D2UnitStrc;
void sub_00000001402544F0(D2UnitStrc* unit, int stat, int amount);   // 0x00000001402544F0

struct Record_14006CAE0
{
    char aData[0x32];
    short nBaseId;           // 0x32
    char aRest[0x1FC - 0x34];
};
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0

struct Level_1403D5920
{
    char unk00[0x28];
    int nValue;              // 0x28
    char unk2C[0x84 - 0x2C];
};
struct D2DataTablesStrc
{
    char unk0000[0xF98];
    unsigned long long nRecords;        // 0xF98
    char unk0FA0[0x1518 - 0xFA0];
    Level_1403D5920* pLevels;           // 0x1518
    int nLevels;                        // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;      // 0x00
    void* pUnused;                      // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Unit_1403D5920
{
    int nType;                          // 0x000
    int nClassId;                       // 0x004
    char unk008[0xD8 - 0x8];
    Defaults_140377340* pDefaults;      // 0x0D8
    char unk0E0[0x1BD - 0xE0];
    unsigned char nVersion;             // 0x1BD
};

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x00000001403D5920
void sub_00000001403D5920(Unit_1403D5920* pUnit, void* pUnused, int bApply)
{
    if (!pUnit || pUnit->nType != 1)
        return;
    Defaults_140377340* pDefaults = pUnit->pDefaults;
    if (!pDefaults ? true : !bApply)
        return;

    Style_140377340 tStyle = sub_0000000140377340(pDefaults, (Unit_140377340*)pUnit);
    sub_00000001403D4E70((Unit*)pUnit, -75);
    unsigned int nSecond = 300;
    int nFirst = 300;
    int nIndex = tStyle.nFirst;
    D2DataTablesStrc* pTables = GetTables(pDefaults->nVersion);
    nIndex = nIndex > 0 ? nIndex : 0;
    int nLast = pTables->nLevels - 1;
    Level_1403D5920* pLevel = &pTables->pLevels[nIndex < nLast ? nIndex : nLast];
    if (pLevel)
    {
        nSecond = pLevel->nValue * 3;
        nFirst = nSecond;
        if (pUnit->nType == 1)
        {
            int nId0 = pUnit->nClassId;
            int nId = nId0;
            Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nVersion, nId);
            if (pRecord)
                nId = pRecord->nBaseId;
            if (nId >= 0 && nId < (int)GetTables(pDefaults->nVersion)->nRecords && (short)nId == 0x76)
                nFirst = nSecond / 2;
        }
    }
    sub_00000001402544F0((D2UnitStrc*)pUnit, 0x19, nFirst);
    sub_00000001402544F0((D2UnitStrc*)pUnit, 0x77, nSecond);
}
