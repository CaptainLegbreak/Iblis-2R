#include "D2Assert.h"

struct D2GameStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
};

struct StaticPath_1404B3110
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct AiParam_1404B3110
{
    char unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};

struct MonsterData_1404B3110
{
    char unk0x00[0x38];
    AiParam_1404B3110* pAiParam;            // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    MonsterData_1404B3110* pMonsterData;    // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        StaticPath_1404B3110* pStaticPath;
    };
};

struct AiTick_1404B3110
{
    char unk0x00[0x44];
    int nOffsetX;                           // 0x44
    int nOffsetY;                           // 0x48
    int nRoll;                              // 0x4C
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline D2UnitStrc* GetOwner_1404B3110(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    AiParam_1404B3110* pAiParam = pUnit->pMonsterData->pAiParam;
    if (!pAiParam || !pAiParam->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiParam->pGame, pAiParam->nOwnerType, pAiParam->nOwnerId);
}

// Records where the monster stands relative to its owner; when it is its own owner, also rolls 0-99.
// 0x00000001404B3110
void sub_00000001404B3110(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTick_1404B3110** ppTick)
{
    D2UnitStrc* pOwner = GetOwner_1404B3110(pUnit);
    D2_ASSERT(pOwner);

    int nOwnerX = UNITS_GetX(pOwner);
    int nOwnerY = UNITS_GetY(pOwner);
    int nX = UNITS_GetX(pUnit);
    int nY = UNITS_GetY(pUnit);
    AiTick_1404B3110* pTick = *ppTick;
    pTick->nOffsetX = nX - nOwnerX;
    pTick->nOffsetY = nY - nOwnerY;
    if (pOwner == pUnit)
        pTick->nRoll = SEED_RollRandomNumber(&pUnit->pSeed) % 100;
}
