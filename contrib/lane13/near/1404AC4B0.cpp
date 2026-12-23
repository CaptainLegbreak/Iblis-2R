// Makes the target the monster's AI target when it has none yet, or when it is at least as close as the current
// one (by squared distance); a null target clears the AI target.
#include "D2Assert.h"

struct D2UnitStrc;

// Actual verified hash-bucket helper (0x140377260), defined here as internal noinline so the compiler sees the
// registers it preserves (the GUID stays in r8 across the call, as in retail).
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

__declspec(noinline)
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

struct D2DynamicPathStrc_4AC4B0
{
    unsigned short wPrecisionX;                 // 0x00
    unsigned short wPosX;                       // 0x02
    unsigned short wPrecisionY;                 // 0x04
    unsigned short wPosY;                       // 0x06
    char _unk0x08[0x8];
    int dwStaticX;                              // 0x10 (static path)
    int dwStaticY;                              // 0x14 (static path)
};

struct D2AiControlStrc
{
    char _unk0x00[0x44];
    int dwAiParam[3];                           // 0x44
};

struct D2MonsterDataStrc_4AC4B0
{
    char _unk0x00[0x38];
    D2AiControlStrc* pAiControl;                // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                             // 0x000
    unsigned int dwClassId;                     // 0x004
    int dwUnitId;                               // 0x008
    int dwAnimMode;                             // 0x00C
    D2MonsterDataStrc_4AC4B0* pMonsterData;     // 0x010
    char _unk0x018[0x20];
    D2DynamicPathStrc_4AC4B0* pPath;            // 0x038
    char _unk0x040[0xD8 - 0x40];
    D2GameStrc* pGame;                          // 0x0D8
    char _unk0x0E0[0x158 - 0xE0];
    D2UnitStrc* pListNext;                      // 0x158
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = nullptr;
    if (!(pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)) return pAiControl; pAiControl = pUnit->pMonsterData->pAiControl; return pAiControl;
}

inline D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pGame;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppList)
    {
        for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->dwUnitId == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pPath->dwStaticX;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pPath->dwStaticY;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->wPosY;
        return 0;
    }
}

// 0x00000001404AC4B0
void sub_00000001404AC4B0(D2UnitStrc* pMonster, D2UnitStrc* pTarget)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pMonster);
    if (pTarget)
    {
        int nTargetGUID = pAiControl->dwAiParam[0];
        D2UnitStrc* pCurrent = SUNIT_GetServerUnit(SUNIT_GetGameFromUnit(pMonster), UNIT_MONSTER, nTargetGUID);
        if (pCurrent)
        {
            int nNewDistance = sub_0000000140413030(pMonster, UNITS_GetXPosition(pTarget), UNITS_GetYPosition(pTarget));
            if (nNewDistance > sub_0000000140413030(pMonster, UNITS_GetXPosition(pCurrent), UNITS_GetYPosition(pCurrent)))
                return;
        }
        pAiControl->dwAiParam[0] = pTarget->dwUnitId;
    }
    else
    {
        pAiControl->dwAiParam[0] = -1;
    }
}
