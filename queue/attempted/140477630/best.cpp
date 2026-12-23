#include "D2Assert.h"

struct D2RoomCollisionGridStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
    char unk0x10[0x10];
    unsigned short* pMask;                  // 0x20
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x38];
    D2RoomCollisionGridStrc* pCollisionGrid; // 0x38
};
struct D2SkillStrc
{
    char unk0x00[0x24];
    int nParam1;                                 // 0x24
    int nParam2;                                 // 0x28
    int nTargetType;                           // 0x2C
    int nTargetGUID;                              // 0x30
    unsigned char nCount;                   // 0x34
};
struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    unsigned char nTypeFlag;                // 0x30
    char unk0x31[0x43];
    int nField74;                           // 0x74
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0xE8];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x20];
    UnitEvent* pLinkedUnits;                // 0x148
};
struct D2MonRegDataStrc
{
    char unk0x00[0x2DC];
    int nMonstersKilled;                    // 0x2DC
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0xC9];
    D2MonRegDataStrc* pMonReg[1017];        // 0x1D0
};
struct D2SkillsTxt
{
    char unk0x000[0x13C];
    short wOverlay;                         // 0x13C
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1268];
    int nRecords_1268;                      // 0x1268
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct SpawnArgs
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* pField10;                         // 0x10
    int nTargetType;                           // 0x18
    int nTargetGUID;                              // 0x1C
    int nField20;                           // 0x20
    int nParam1;                                 // 0x24
    int nParam2;                                 // 0x28
    int nRadius;                            // 0x2C
    unsigned short wField30;                // 0x30
    void* pField38;                         // 0x38
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nParam1, int nParam2);   // 0x000000014029DA80
struct SpawnArgs_140430680;
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
struct Unit;
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSet);   // 0x000000014037A2E0
void sub_00000001402AC920(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int nMask);   // 0x00000001402AC920
bool sub_0000000140280D90(Unit* pUnit);   // 0x0000000140280D90
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
void sub_0000000140453320(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit);   // 0x0000000140453320
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset

inline D2SkillStrc* SKILLS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2SkillListStrc* const& pSkills = pUnit->pSkills;
    if (!pSkills)
        return nullptr;
    return pSkills->pUsedSkill;
}

__forceinline D2UnitStrc* MONSTER_Spawn(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nParam1, int nParam2, int nTargetType, int nTargetGUID, int nRadius, unsigned short wFlags)
{
    SpawnArgs tArgs;
    tArgs.pField38 = nullptr;
    tArgs.nField20 = 0;
    tArgs.nTargetType = nTargetType;
    tArgs.nTargetGUID = nTargetGUID;
    tArgs.pRoom = pRoom;
    tArgs.nRadius = nRadius;
    tArgs.pGame = pGame;
    tArgs.pField10 = nullptr;
    tArgs.wField30 = wFlags;
    tArgs.nParam1 = nParam1;
    tArgs.nParam2 = nParam2;
    return static_cast<D2UnitStrc*>(Spawn(reinterpret_cast<SpawnArgs_140430680*>(&tArgs)));
}

inline int DATATBLS_IsOverlay(D2GameStrc* pGame, short nOverlay)
{
    return nOverlay >= 0 && nOverlay < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nRecords_1268;
}

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (pUnit)
    {
        UnitEvent* pNext;
        for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
        {
            pNext = pEvent->next;
            if (pEvent->type == nType)
                sub_0000000140335020(pGame, pEvent);
        }
    }
}

__forceinline void COLLISION_ResetMask(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int nMask)
{
    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (pRoom)
    {
        D2RoomCollisionGridStrc* pGrid = pRoom->pCollisionGrid;
        if (pGrid && pGrid->pMask)
        {
            nX -= pGrid->nSubtileX;
            nY -= pGrid->nSubtileY;
            nY *= pGrid->nWidth;
            pGrid->pMask[static_cast<long long>(nY) + nX] &= static_cast<unsigned short>(~nMask);
        }
    }
}

// COLLISION_ResetMaskWithPattern (0x00000001402AC750) for the small footprint, the only one asked for here.
__forceinline void COLLISION_ResetSmallMask(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int nMask)
{
    sub_00000001402AC920(pRoom, nX, nY, nMask);
    COLLISION_ResetMask(pRoom, nX, nY, 0x1000);
}

inline int MONSTERS_CheckTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    return pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlag & nFlag);
}

inline int MONSTERS_GetLevelId(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nField74;
    return 0;
}

// The spawned monster counts as one more of its level's dead, so that the level can still be cleared.
inline void MONSTERREGION_CountSpawned(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (MONSTERS_CheckTypeFlag(pUnit, 2))
        return;
    D2MonRegDataStrc* pMonReg = pGame->pMonReg[MONSTERS_GetLevelId(pUnit)];
    if (!STATLIST_GetUnitAlignment(pUnit) && pMonReg)
        ++pMonReg->nMonstersKilled;
}

// SKILLS_SrvDo091_Nest_EvilHutSpawner: puts as many monsters as the skill asks for at its position, each further out than the last.
// 0x0000000140477630
int sub_0000000140477630(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt)
        return 0;
    D2SkillStrc* pSkill = SKILLS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    EVENT_DeleteEvent(pGame, pUnit, 1);
    SUNIT_SetUninterruptable(pUnit, 0);
    const int nX = pSkill->nParam1;
    const int nY = pSkill->nParam2;
    const int nMonsterId = pSkill->nTargetType;
    const int nAnimMode = pSkill->nTargetGUID;
    const unsigned int nCount = pSkill->nCount;
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);
    if (!pRoom || !nX || !nY)
        return 0;
    COLLISION_ResetSmallMask(pRoom, nX, nY, 0x100);
    bool bSuccess = true;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        D2UnitStrc* pMonster = MONSTER_Spawn(pGame, pRoom, nX, nY, (short)nMonsterId, nAnimMode, i + 1, 0);
        if (!pMonster)
        {
            bSuccess = false;
            continue;
        }
        pMonster->dwFlags |= 0x4020000;
        if (DATATBLS_IsOverlay(pGame, pSkillsTxt->wOverlay))
            UNITS_SetOverlay(pMonster, pSkillsTxt->wOverlay);
        if (sub_0000000140280D90(reinterpret_cast<Unit*>(pUnit)))
        {
            MONSTERREGION_CountSpawned(pGame, pMonster);
            sub_0000000140453320(pGame, pUnit, pMonster);
        }
    }
    return bSuccess;
}
