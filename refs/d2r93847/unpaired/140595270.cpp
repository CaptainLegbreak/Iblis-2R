// Adapted from Iblis-Codex OBJMODE_IsMonsterShrineCandidate (1.14d, Source/D2Game/Objects/ObjMode.cpp) and D2MOO (MIT).
// The monstats record comes through CmnAccess.h's monster-data accessor (asserts 352 and 359), inlined.
#include "D2Assert.h"

struct D2MonStatsTxt;

struct D2MonsterDataStrc
{
    const D2MonStatsTxt* pMonstatsTxt;               // +0x00
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    int dwUnitId;                                    // +0x08
    int dwAnimMode;                                  // +0x0C
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

struct D2MonStats2Txt
{
    char _unk0x00[0xB];
    unsigned char nHeight;                           // +0x0B
};

const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400975B0
int sub_00000001401A2D30(unsigned char nDataSet, int nClassId, int nKind);   // 0x00000001401A2D30
int sub_00000001402F32D0(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001402F32D0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);  // 0x00000001402F4190
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
bool sub_000000014038E0E0(D2UnitStrc* pUnit, bool bArg);   // 0x000000014038E0E0
bool sub_000000014038E870(D2UnitStrc* pUnit, unsigned int nFlag);   // 0x000000014038E870
int MONSTERS_GetBossFlag(const D2MonStatsTxt* pMonStatsTxtRecord, D2UnitStrc* pUnit);   // 0x00000001403AEFF0
int MONSTERS_IsDead(D2UnitStrc* pMonster);   // 0x00000001403AF150
int MONSTERS_IsPrimeEvil(D2UnitStrc* pUnit);   // 0x00000001403B0250

static __forceinline const D2MonStatsTxt* MONSTER_GetMonStatsTxtFromUnit(D2UnitStrc* pUnit)
{
#line 352 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
#line 359 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pMonsterData);
        if (pUnit->pMonsterData)
        {
            return pUnit->pMonsterData->pMonstatsTxt;
        }
    }
    return nullptr;
}

// 0x0000000140595270
int OBJMODE_IsMonsterShrineCandidate(unsigned char nDataSet, D2UnitStrc* pMonster, D2UnitStrc* pUnit1)
{
    if (pMonster == pUnit1)
    {
        return 0;
    }

    if (UNITS_GetUnitType(pMonster) != 1)
    {
        return 0;
    }

    if (sub_00000001402F32D0(pUnit1, pMonster) == 1)
    {
        return 0;
    }

    if (STATLIST_GetUnitAlignment(pMonster) != 0)
    {
        return 0;
    }

    if (MONSTERS_IsDead(pMonster))
    {
        return 0;
    }

    const unsigned int nMode = UNITS_GetUnitMode(pMonster);
    if (nMode != 1 && nMode != 2)
    {
        return 0;
    }

    if (!sub_00000001401A2D30(nDataSet, UNITS_GetUnitClassId(pMonster, "D2Game\\src\\Objects\\ObjMode.cpp", 1534), 2))
    {
        return 0;
    }

    const D2MonStats2Txt* pMonStats2TxtRecord = DATATBLS_GetMonStats2TxtRecord(nDataSet, UNITS_GetUnitClassId(pMonster, "D2Game\\src\\Objects\\ObjMode.cpp", 1541));
    if (!pMonStats2TxtRecord || !pMonStats2TxtRecord->nHeight)
    {
        return 0;
    }

    const D2MonStatsTxt* pMonStatsTxtRecord = MONSTER_GetMonStatsTxtFromUnit(pMonster);
    if (!pMonStatsTxtRecord)
    {
        return 0;
    }

    if (MONSTERS_GetBossFlag(pMonStatsTxtRecord, pMonster))
    {
        return 0;
    }

    if (MONSTERS_IsPrimeEvil(pMonster))
    {
        return 0;
    }

    if (sub_000000014038E0E0(pMonster, true))
    {
        return 0;
    }

    if (sub_000000014038E870(pMonster, 0x600))
    {
        return 0;
    }

    return 1;
}
