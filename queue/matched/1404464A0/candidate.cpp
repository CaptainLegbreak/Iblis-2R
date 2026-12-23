#include "D2Assert.h"

// SKILLS_EventFunc24_EnergyShield (1.14d 0x005CA6C0 in Source/D2Game/SKILLS/SkillSor.cpp, body from Iblis-Codex), D2R
// form: the damage fields the shield takes from are a local table of pointers, the record getters take the data set.

struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short wPosX;                   // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short wPosY;                   // 0x006
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nXPos;                              // 0x010
    int nYPos;                              // 0x014
};
struct D2StatListStrc
{
    char p000[0x1C];
    int nFlags;                             // 0x01C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[0x30];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p000[0x2D0];
    int nStates;                            // 0x2D0
    char p2D4[0xF94];
    int nRecords_1268;             // 0x1268
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
extern const unsigned char g_0000000141728C80[];   // 0x0000000141728C80

struct Record_1401B7560
{
    char p000[0xA0];
    short nState;                           // 0x0A0
    char p0A2[0xC0];
    short nOverlay;                      // 0x162
    char p164[0x2C];
    int dwCalc[2];                          // 0x190
};
struct Record_1402B5C00
{
    short nKey;                             // 0x00
    char pad2[0x8 - 0x2];
    int nId;                                // 0x08
    int enabled;                          // 0x0C
};
struct Damage_1404464A0
{
    char p000[0x18];
    int nPhysical;                          // 0x018
    char p01C[0x4];
    int nFire;                              // 0x020
    char p024[0x8];
    int nLight;                             // 0x02C
    int nMagic;                             // 0x030
    int nCold;                              // 0x034
    char p038[0xE8];
    int nPoison;                            // 0x120
    int nLifeLeech;                         // 0x124
    int nManaLeech;                         // 0x128
};
struct StatRecord;
struct EnergyShieldData_1404464A0
{
    int* pDamage;                           // 0x00
    int bPlayerOnly;                        // 0x08
};

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type name this unit uses
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type name this unit uses
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
// iblis: differs the same object under the type name this unit uses
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
// iblis: differs the same object under the type name this unit uses
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bHigh, int nId);   // 0x00000001402B5C00
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
// iblis: differs the same object under the type name this unit uses
unsigned char sub_0000000140281230(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140281230
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, D2StatListStrc* pStatList);   // 0x0000000140253270
// iblis: differs the same object under the type name this unit uses
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > nValue >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

inline int UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStat << 16) | nLayer, pRecord);
}

inline int GetHirelingTypeId(D2UnitStrc* pUnit)
{
    const unsigned char nVersion = pUnit->tableIndex;
    Record_1402B5C00* pRecord = sub_00000001402B5C00(nVersion, nVersion != 1, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->enabled;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int INVENTORY_GetEightWayDirection(unsigned char nDirection)
{
    return g_0000000141728C80[nDirection];
}

// 0x00000001404464A0
int sub_00000001404464A0(D2GameStrc* pGame, int nEvent, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, Damage_1404464A0* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pAttacker)
        return 0;

    if (!pDamage)
        return 0;

    EnergyShieldData_1404464A0 aEnergyShieldData[8] =
    {
        { &pDamage->nPhysical, 0 },
        { &pDamage->nFire, 0 },
        { &pDamage->nLight, 0 },
        { &pDamage->nCold, 0 },
        { &pDamage->nMagic, 0 },
        { &pDamage->nPoison, 1 },
        { &pDamage->nLifeLeech, 1 },
        { &pDamage->nManaLeech, 1 },
    };

    const int nSkill = nSkillId;
    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (!pSkillsTxtRecord)
        return 0;

    if (pSkillsTxtRecord->nState < 0 || pSkillsTxtRecord->nState >= GetTables(pGame->nItemsTxtVersion)->nStates
        || !sub_0000000140254A60(pAttacker, pSkillsTxtRecord->nState))
        return 0;

    const int nMultiplier = sub_00000001402C1610(pGame->nItemsTxtVersion, pAttacker, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nMultiplier <= 0)
        return 0;

    int nMana = UnitGetStatValue(pAttacker, 8, 0);
    int nDivisor = sub_00000001402C1610(pGame->nItemsTxtVersion, pAttacker, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
    if (nDivisor <= 0)
        nDivisor = 1;

    int bIsPlayer = 1;
    if (pUnit && (pUnit->dwUnitType != 1 || GetHirelingTypeId(pUnit)))
        bIsPlayer = 0;

    int nAbsorbedDamage = 0;
    for (unsigned int i = 0; i < 8; ++i)
    {
        if (!aEnergyShieldData[i].bPlayerOnly || bIsPlayer)
        {
            int* pDamageValue = aEnergyShieldData[i].pDamage;
            const int nDamage = *pDamageValue;
            if (nDamage > 0)
            {
                int nAbsorb = ApplyRatio(nDamage, nMultiplier, 100);
                const int nMax = ApplyRatio(nMana, 16, nDivisor);
                if (nAbsorb >= nMax)
                    nAbsorb = nMax;

                nMana -= ApplyRatio(nAbsorb, nDivisor, 16);
                *pDamageValue = nDamage - nAbsorb;
                nAbsorbedDamage += nAbsorb;
                nMana = nMana > 0 ? nMana : 0;
            }
        }
    }

    nMana = nMana > 0 ? nMana : 0;
    STATLIST_SetUnitStat(pAttacker, 8, nMana, 0);

    if (pUnit && nAbsorbedDamage > 0 && pSkillsTxtRecord->nOverlay >= 0 && pSkillsTxtRecord->nOverlay <= GetTables(pGame->nItemsTxtVersion)->nRecords_1268)
    {
        const int nDirection = sub_0000000140281230(pAttacker, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit));
        const int nOffset = INVENTORY_GetEightWayDirection(nDirection);
        UNITS_SetOverlay(pAttacker, pSkillsTxtRecord->nOverlay + nOffset);
    }

    if (nMana <= 0)
    {
        D2StatListStrc* pStatList = sub_0000000140254A60(pAttacker, pSkillsTxtRecord->nState);
        if (pStatList)
        {
            sub_0000000140252850(pAttacker->tableIndex, pStatList);
            if (pStatList->nFlags >= 0)
            {
                STATLIST_FreeStatList(pGame->nItemsTxtVersion, pStatList);
                return 1;
            }
        }
        else
        {
            sub_000000014029D1C0(pAttacker, pSkillsTxtRecord->nState, 0);
        }
    }

    return 1;
}
