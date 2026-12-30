#include <string.h>
#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x69];
    int frame;                              // 0x170
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x28];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x68];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    void* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwMode;                             // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x8];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0xC0];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x95];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x104];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x40];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x8];
    unsigned char nDifficulty;              // 0x3C
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nAnimMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nAnimMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nAnimMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nAnimMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    AITACTICS_UseSkill((Game*)pGame, (Unit*)pUnit, nAnimMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x8];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nYPos;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return PATH_GetXPosition(pUnit->pPath);
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return PATH_GetYPosition(pUnit->pPath);
        return 0;
    }
}
struct D2SubtileRectStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x80];
    D2SubtileRectStrc tCoords;              // 0x80
    D2SeedStrc tSeed;                       // 0xA0
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct D2DataTablesStrc
{
    char unk0x000[0xF60];
    int nMonStatsTxtRecordCount;            // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + (unsigned long long)pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&nSeed + 4);
    pSeed->nLowSeed = *(unsigned int*)((char*)&nSeed + 0);
    return pSeed->nLowSeed;
}
__forceinline int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (((unsigned int)nMax - 1) & nMax)
        return SEED_Roll(pSeed) % nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}
int sub_00000001402514D0(unsigned char nVersion, D2ActiveRoomStrc* pRoom, int nMonsterId);   // 0x00000001402514D0
// iblis: differs the same object under the type this unit uses
struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* pRoomCoordList;                        // 0x10
    int nMonsterId;                         // 0x18
    int nAnimMode;                              // 0x1C
    int nUnitGUID;                             // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nMaxSearchRings;                             // 0x2C
    short nFlags;                           // 0x30
    void* p38;                        // 0x38
    D2UnkMonCreateStrc() : pGame(nullptr), pRoom(nullptr), pRoomCoordList(nullptr), nMonsterId(0), nAnimMode(0), nUnitGUID(0), nX(0), nY(0), nMaxSearchRings(0), nFlags(0), p38(nullptr) {}
};
D2UnitStrc* sub_00000001403E3D80(D2UnkMonCreateStrc* pParams);   // 0x00000001403E3D80
inline D2UnitStrc* MONSTERSPAWN_SpawnAtUnit(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags)
{
    D2UnkMonCreateStrc tParams;
    tParams.nUnitGUID = 0;
    tParams.nMonsterId = nMonsterId;
    tParams.nAnimMode = nAnimMode;
    tParams.pRoom = pRoom;
    tParams.nMaxSearchRings = nMaxSearchRings;
    tParams.pGame = pGame;
    tParams.pRoomCoordList = nullptr;
    tParams.nFlags = nFlags;
    tParams.nX = nX;
    tParams.nY = nY;
    return sub_00000001403E3D80(&tParams);
}
inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, short nMonsterId)
{
    if (nMonsterId < 0 || nMonsterId >= DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount)
        return -1;
    return nMonsterId;
}
inline D2SeedStrc* DUNGEON_GetSeed(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? &pRoom->tSeed : nullptr;
}
inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2SubtileRectStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
        memset(pCoords, 0, sizeof(*pCoords));
    else
        *pCoords = pRoom->tCoords;
}
inline void MONSTERSPAWN_GetSpawnArea(D2ActiveRoomStrc* pRoom, int* pX, int* pY, int* pWidth, int* pHeight)
{
    D2SubtileRectStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    *pX = tCoords.nX + 1;
    *pY = tCoords.nY + 1;
    *pWidth = tCoords.nWidth - 1;
    *pHeight = tCoords.nHeight - 1;
}
__forceinline int MONSTERSPAWN_FindSpawnPoint(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nMonsterId, int* pX, int* pY)
{
    int nRoomX, nRoomY, nWidth, nHeight;
    MONSTERSPAWN_GetSpawnArea(pRoom, &nRoomX, &nRoomY, &nWidth, &nHeight);
    D2SeedStrc* pSeed = DUNGEON_GetSeed(pRoom);
    int bFound = 0;
    int nX = 0;
    int nY = 0;
    for (int i = 0; i < 20; ++i)
    {
        nX = SEED_RollLimited(pSeed, nWidth) + nRoomX;
        nY = SEED_RollLimited(pSeed, nHeight) + nRoomY;
        if (MONSTERSPAWN_SpawnAtUnit(pGame, pRoom, nX, nY, nMonsterId, 1, -1, 1))
        {
            bFound = 1;
            break;
        }
    }
    if (!bFound)
        return 0;
    *pX = nX;
    *pY = nY;
    return 1;
}
inline void AITHINK_Die(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
}

// Lets out a monster of its own kind into the room every so often near a target, and dies when its brood is spent.
// 0x000000014045E510
void sub_000000014045E510(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (!pAiControl->dwAiParam[0])
        pAiControl->dwAiParam[1] = pMonStatsTxt->wAiParam[0][nDifficulty];
    if (nDistance <= pMonStatsTxt->wAiParam[1][nDifficulty])
    {
        if (pAiControl->dwAiParam[1] <= 0)
        {
            AITHINK_Die(pGame, pUnit);
            return;
        }
        if (pAiControl->dwAiParam[0] <= pGame->frame)
        {
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        const unsigned char nVersion = pGame->nVersion;
const int nMonsterId = sub_00000001402514D0(nVersion, pRoom, MONSTERS_ValidateMonsterId(nVersion, 0x60));
    int nX;
    int nY;
    if (MONSTERSPAWN_FindSpawnPoint(pGame, pRoom, nMonsterId, &nX, &nY))
    {
        if (MONSTERSPAWN_SpawnAtUnit(pGame, pRoom, nX, nY, nMonsterId, 1, 2, 0x42))
        {
            --pAiControl->dwAiParam[1];
            pAiControl->dwAiParam[0] = pGame->frame + pMonStatsTxt->wAiParam[2][nDifficulty];
        }
    }
        }
    }
    sub_00000001403D47E0(pGame, pUnit, 15);
}
