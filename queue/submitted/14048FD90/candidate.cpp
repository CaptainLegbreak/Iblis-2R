#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x000[0x90];
    short nAiParam1[3];                     // 0x090
    short nAiParam2[3];                     // 0x096
    short nAiParam3[3];                     // 0x09C
    short nAiParam4[3];                     // 0x0A2
    short nAiParam5[3];                     // 0x0A8
    char unk0x0AE[0x116];
    short nSkill1;                          // 0x1C4
    char unk0x1C6[0xE];
    unsigned char nSk1Mode;                 // 0x1D4
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x10];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0xC];
    unsigned char nDifficulty;              // 0x3C
};

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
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

__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % static_cast<unsigned int>(nMax);
    return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) & (nMax - 1);
}

struct Coord
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct D2ActiveRoomStrc;
extern const int g_0000000141734030[5];   // 0x0000000141734030
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc* pRoom, Coord* pCoord, Coord* pOut, int nSize, unsigned int nMask, unsigned int nMask2, int nAdjacent, int nTries, int nArg9);   // 0x00000001402ACDB0
int UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x000000014042C5B0
int sub_000000014048FC40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FC40

inline D2ActiveRoomStrc* DUNGEON_FindFreeCoords(D2ActiveRoomStrc* pRoom, Coord* pCoord, int nSize, unsigned int nMask, int nArg9)
{
    return FreeCoordinatesImpl(pRoom, pCoord, nullptr, nSize, nMask, nMask, 0, 50, nArg9);
}

struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    void* pReserved20;                      // 0x20
    void* pReserved28;                      // 0x28
};
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pModeChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pModeChange, int bSet);   // 0x00000001403E4A40

__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, &tModeChange);
    tModeChange.target = pTarget;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}

// Now and then, or while there is none yet, calls helpers in (0x000000014048FC40); otherwise casts one of five skills, each a few times in a row, at a free
// point near the target and waits between two casts.
// 0x000000014048FD90
void sub_000000014048FD90(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if ((pAiControl->dwAiParam[2] == 0 || static_cast<int>(static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % 100) < 3) && sub_000000014048FC40(pGame, pUnit))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 0, pTarget);
        return;
    }
    if (pAiControl->dwAiParam[2] == 0)
        pAiControl->dwAiParam[2] = 1;
    const int nDelay = pMonStatsTxt->nAiParam2[nDifficulty];
    if (pAiControl->dwAiParam[2] - pGame->dwGameFrame + nDelay > 0)
    {
        sub_000000014042C5B0(pGame, pUnit, nDelay);
        return;
    }
    if (pTarget && static_cast<int>(static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % 100) < pMonStatsTxt->nAiParam1[nDifficulty])
    {
        int nSkill;
        if (pAiControl->dwAiParam[1] <= 0)
        {
            nSkill = static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % 5;
            pAiControl->dwAiParam[0] = nSkill;
            pAiControl->dwAiParam[1] = pMonStatsTxt->nAiParam5[nDifficulty];
        }
        else
        {
            nSkill = pAiControl->dwAiParam[0];
            --pAiControl->dwAiParam[1];
        }
        Coord tCoord;
        tCoord.x = UNITS_GetXPosition(pTarget) + SEED_RollLimitedRandomNumber(pSeed, 2 * pMonStatsTxt->nAiParam4[nDifficulty]) - pMonStatsTxt->nAiParam4[nDifficulty];
        tCoord.y = UNITS_GetYPosition(pTarget) + SEED_RollLimitedRandomNumber(pSeed, 2 * pMonStatsTxt->nAiParam4[nDifficulty]) - pMonStatsTxt->nAiParam4[nDifficulty];
        if (DUNGEON_FindFreeCoords(UNITS_GetRoom(pUnit), &tCoord, 2, 0x805, 3))
        {
            UseSkill(pGame, pUnit, 4, g_0000000141734030[nSkill], nullptr, tCoord.x, tCoord.y, 0);
            pAiControl->dwAiParam[2] = pGame->dwGameFrame;
            return;
        }
        sub_000000014042C5B0(pGame, pUnit, 15);
        return;
    }
    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->nAiParam2[nDifficulty]);
}
