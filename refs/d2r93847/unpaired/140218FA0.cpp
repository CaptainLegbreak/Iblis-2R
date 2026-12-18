// 0x0000000140218FA0  Source/D2Client/Unit/PlrSkills.cpp
// Adapted from Iblis-Codex's PLRSKILLS_ApplyStateMonster (1.14d).

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2StatListStrc;

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pList, int nStat, unsigned short nLayer);   // 0x00000001402F5DF0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void MONSTER_ChangeMonsterClass(D2UnitStrc* pUnit, unsigned short nClassId);   // 0x00000001401A33B0
void UNITMODE_SetUnitMode(D2UnitStrc* pUnit, int nMode);   // 0x00000001400F9860
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int PATH_GetXPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A30
void PATH_FacePoint(D2DynamicPathStrc* pPath, int nX, int nY, int bImmediate);   // 0x00000001403416C0

static __forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }

    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}

static __forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }

    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}

// 0x0000000140218FA0
void PLRSKILLS_ApplyStateMonster(D2UnitStrc* pUnit, int nState)
{
#line 324 "D2Client\\src\\Unit\\PlrSkills.cpp"
    D2_ASSERT(UNITS_GetUnitType(pUnit) == 1);
    if (UNITS_GetUnitType(pUnit) != 1)
    {
        return;
    }

    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nState);
    if (!pStatList)
    {
        return;
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const int nValue = STATLIST_GetStatValue(nDataSet, pStatList, 355, 0);
    const unsigned int nMode = UNITS_GetUnitMode(pUnit);
    MONSTER_ChangeMonsterClass(pUnit, nValue);
    UNITMODE_SetUnitMode(pUnit, nMode == 8 ? 8 : 1);

    if (nValue == 0x21F)
    {
        D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
        const int nY = CLIENTS_GetUnitY(pUnit) + 10;
        const int nX = CLIENTS_GetUnitX(pUnit);
        PATH_FacePoint(pPath, nX, nY, 1);
    }
}
