// Adapted from Iblis-Codex SKILLS_SrvDo135_MinionSpawner (1.14d), D2MOO SkillNec.cpp.
struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    int _unk0x00[0x41];
    unsigned short _unk0x104;
    unsigned char nDataFlag;                         // +0x106
};

struct D2SkillsTxt
{
    int _unk0x00[0x4F];
    short nPetTeleportOverlay;                       // +0x13C
};

struct D2SkillStrc
{
    int _unk0x00[0x9];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nParam3;                                     // +0x2C
    int nParam4;                                     // +0x30
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataFlag, int nSkillId);   // 0x0000000140097790
int sub_0000000140214160(unsigned char nTableSet);   // 0x0000000140214160
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nUnused);   // 0x0000000140349020
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
void sub_000000014034E8D0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E8D0
void sub_000000014034EF50(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x000000014034EF50
void sub_000000014034F010(D2UnitStrc* pUnit, int bSet);   // 0x000000014034F010
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int a7, short a8);   // 0x0000000140492CF0

// 0x0000000140587330
int SKILLS_SrvDo135_MinionSpawner(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataFlag, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nX = pSkill->nParam1;
    const int nY = pSkill->nParam2;
    const int nMonsterId = pSkill->nParam3;
    const int nAnimMode = pSkill->nParam4;
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);
    if (!pRoom)
    {
        return 0;
    }

    D2UnitStrc* pMonster = SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, nAnimMode, -1, 0);
    if (!pMonster)
    {
        pMonster = SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, nAnimMode, 4, 0);
        if (!pMonster)
        {
            return 0;
        }
    }

    sub_000000014034E8D0(pMonster, 1);
    sub_000000014034F010(pMonster, 1);
    sub_000000014034EF50(pMonster, pUnit);
    if (pSkillsTxtRecord->nPetTeleportOverlay >= 0 && pSkillsTxtRecord->nPetTeleportOverlay < sub_0000000140214160(pGame->nDataFlag))
    {
        UNITS_SetOverlay(pMonster, pSkillsTxtRecord->nPetTeleportOverlay, 0);
    }
    return 1;
}
