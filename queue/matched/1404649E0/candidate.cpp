#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2SkillStrc
{
    char unk0x00[0x24];
    int nParam1;                                 // 0x24
    int nParam2;                                 // 0x28
    int nTargetType;                           // 0x2C
    int nTargetGUID;                              // 0x30
};
struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2UnitStrc
{
    char unk0x00[0x100];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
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
struct Owner;
void sub_0000000140281150(Unit* pUnit, Owner* pOwner);   // 0x0000000140281150
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset

inline D2SkillStrc* SKILLS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills ? pUnit->pSkills->pUsedSkill : nullptr;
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

// Puts the monster that the skill holds at the skill's position, close by when that place is taken, and owns it.
// 0x00000001404649E0
int sub_00000001404649E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
    if (!pSkillsTxt)
        return 0;
    D2SkillStrc* pSkill = SKILLS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;
    const int nTargetType = pSkill->nTargetType;
    const int nTargetGUID = pSkill->nTargetGUID;
    const int nParam1 = pSkill->nParam1;
    const int nParam2 = pSkill->nParam2;
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nParam1, nParam2);
    if (!pRoom)
        return 0;
    D2UnitStrc* pMonster = MONSTER_Spawn(pGame, pRoom, nParam1, nParam2, nTargetType, nTargetGUID, -1, 0);
    if (!pMonster)
        pMonster = MONSTER_Spawn(pGame, pRoom, nParam1, nParam2, nTargetType, nTargetGUID, 4, 0);
    if (!pMonster)
        return 0;
    pMonster->dwFlags |= 0x4020000;
    sub_0000000140281150(reinterpret_cast<Unit*>(pMonster), reinterpret_cast<Owner*>(pUnit));
    if (DATATBLS_IsOverlay(pGame, pSkillsTxt->wOverlay))
        UNITS_SetOverlay(pMonster, pSkillsTxt->wOverlay);
    return 1;
}
