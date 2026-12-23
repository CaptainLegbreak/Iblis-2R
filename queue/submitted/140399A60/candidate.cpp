// iblis: std:c++17
#include "D2Assert.h"

// The unit's path: a fixed one for objects, items and tiles, a moving one (which may be missing) for the rest.
struct Path
{
    unsigned short n00;                     // 0x00
    unsigned short x;                       // 0x02
    unsigned short n04;                     // 0x04
    unsigned short y;                       // 0x06
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int staticX;                            // 0x10
    int staticY;                            // 0x14
    char unk0x18[0x68];
    float fDirection;                       // 0x80
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc;
struct D2AiControlStrc
{
    char unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
    char unk0x70[0x20];
    int nMinions;                           // 0x90
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x20];
    Path* pPath;                            // 0x38
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                  // 0x124
};
inline int PATH_GetX(const Path* pPath)
{
    D2_ASSERT(pPath);
    return pPath->x;
}
inline int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticX;
    default:
        if (pUnit->pPath)
            return PATH_GetX(pUnit->pPath);
        return 0;
    }
}
inline int PATH_GetY(const Path* pPath)
{
    D2_ASSERT(pPath);
    return pPath->y;
}
inline int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticY;
    default:
        if (pUnit->pPath)
            return PATH_GetY(pUnit->pPath);
        return 0;
    }
}

struct Record_14006CAE0
{
    char unk0x00[0x3D];
    unsigned char nFlags3D;                 // 0x3D
};
struct Linked_14006CB50
{
    char unk0x00[6];
    unsigned char nFlags06;                 // 0x06
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
unsigned char sub_0000000140281230(D2UnitStrc* unit, int targetX, int targetY);   // 0x0000000140281230
struct Game;
struct Unit;
unsigned sub_000000014033A600(Game*, Unit*);   // 0x000000014033A600
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void PLAYERPETS_HandlePetDeath(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet);   // 0x0000000140363500
void QUESTS_ParseKill(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker);   // 0x0000000140366330
void SUNITDMG_OpenBarricadeObject(D2UnitStrc* pUnit, int nObjectId);   // 0x0000000140399920
void SUNITDMG_DistributeExperience(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);   // 0x000000014039D870
struct ModeChange
{
    int nSlot;                              // 0x00
    int nValue;                             // 0x04
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    unsigned char nDirection;               // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
};
void sub_00000001403E4A40(D2GameStrc*, ModeChange*, int);   // 0x00000001403E4A40
void sub_00000001403E5120(D2UnitStrc*, int, ModeChange*);   // 0x00000001403E5120
// iblis: differs the same 48-byte block under its dispatch type

extern void* g_0000000141732398[];   // 0x0000000141732398
// A callable that keeps its captures inside; the frame shows its room.
struct Function_14033A7F0
{
    void* pVtbl;                            // 0x00
    D2GameStrc* pGame;                      // 0x08
    void* a10[0x40];
};
void sub_000000014033A7F0(D2GameStrc* pGame, D2UnitStrc* pUnit, Function_14033A7F0* pEach);   // 0x000000014033A7F0
// iblis: differs the class goes by address; the callee destroys it

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
    if (!pAiControl)
        return nullptr;
    if (!pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
inline int MONSTERUNIQUE_CheckMonStatsFlag(unsigned char nVersion, int nClassId)
{
    const Record_14006CAE0* pRecord = sub_000000014006CAE0(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3D & 0x80;
}
inline int MONSTERREGION_CheckMonStats2Flag(unsigned char nVersion, int nClassId)
{
    const Linked_14006CB50* pRecord = sub_000000014006CB50(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags06 & 4;
}
inline float PATH_GetDirection(const Path* pPath)
{
    if (!pPath)
        return 0.0f;
    return pPath->fDirection;
}
inline unsigned char UNITS_GetDirection(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return static_cast<int>(PATH_GetDirection(pUnit->pPath));
}
inline int UNITS_IsRevived(const D2UnitStrc* pUnit)
{
    int nRevived = 0;
    if (pUnit)
        nRevived = pUnit->dwFlagEx >> 31;
    return nRevived;
}

// Kills a player or a monster that can die: tells its owner, its minions, the killer and the quests.
// 0x0000000140399A60
void SUNITDMG_KillMonster(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill)
{
    bool bRevivedPet = false;
    if (!pDefender)
        return;
    const int nUnitType = pDefender->dwUnitType;
    switch (nUnitType)
    {
    case 0:
        if (pDefender->mode == 0 || pDefender->mode == 17)
            return;
        break;
    case 1:
    {
        if (pDefender->mode == 0 || pDefender->mode == 12)
            return;
        if (!MONSTERUNIQUE_CheckMonStatsFlag(pGame->nItemsTxtVersion, pDefender->dwClassId))
            return;
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pDefender);
        if (bPetKill && pOwner && pOwner->dwUnitType == 0)
        {
            bRevivedPet = UNITS_IsRevived(pDefender);
            PLAYERPETS_HandlePetDeath(pGame, pOwner, pDefender);
        }
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pDefender);
        if (pAiControl && pAiControl->nMinions)
        {
            Function_14033A7F0 tEach;
            tEach.pVtbl = g_0000000141732398;
            tEach.pGame = pGame;
            sub_000000014033A7F0(pGame, pDefender, &tEach);
            sub_000000014033A600(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pDefender));
        }
        break;
    }
    default:
        return;
    }
    if (pAttacker && !(pDefender->dwFlagEx & 0x4000000))
        SUNITDMG_DistributeExperience(pGame, pAttacker, pDefender);
    if (pDefender->dwUnitType != 1)
        return;
    ModeChange tChange;
    sub_00000001403E5120(pDefender, 0, &tChange);
    if (pAttacker)
        tChange.nDirection = sub_0000000140281230(pDefender, UNITS_GetX(pAttacker), UNITS_GetY(pAttacker));
    else
        tChange.nDirection = UNITS_GetDirection(pDefender);
    tChange.target = pAttacker;
    sub_00000001403E4A40(pGame, &tChange, 1);
    if (!UNITS_IsRevived(pDefender) && !bRevivedPet)
        QUESTS_ParseKill(pGame, pDefender, pAttacker);
    if (MONSTERREGION_CheckMonStats2Flag(pGame->nItemsTxtVersion, pDefender->dwClassId))
    {
        if (pDefender->dwClassId == 432)
            SUNITDMG_OpenBarricadeObject(pDefender, 571);
        else if (pDefender->dwClassId == 433)
            SUNITDMG_OpenBarricadeObject(pDefender, 572);
    }
}
