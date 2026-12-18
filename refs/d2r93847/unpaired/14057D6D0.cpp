// 0x000000014057D6D0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo098_MonTeleport (1.14d, SkillMonst.cpp). D2R sets the teleported flag
// through 0x14034F490 and no longer refreshes the unit's room.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int UNITS_GetPathTargetX(const D2UnitStrc* pUnit);   // 0x000000014034B8F0
int UNITS_GetPathTargetY(const D2UnitStrc* pUnit);   // 0x000000014034B940
void sub_000000014034F490(D2UnitStrc* pUnit, int bSet);   // 0x000000014034F490
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
int SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int a6, int a7);   // 0x0000000140491CA0
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0

// 0x000000014057D6D0
int sub_000000014057D6D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const int nX = UNITS_GetPathTargetX(pUnit);
    const int nY = UNITS_GetPathTargetY(pUnit);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    pRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pRoom)
    {
        D2UnitStrc* pOwner = AIGENERAL_GetAiOwner(pUnit);
        if (pOwner)
        {
            pRoom = UNITS_GetRoom(pOwner);
        }
    }

    if (!SUNIT_TeleportUnit(pGame, pUnit, pRoom, nX, nY, 0, 0))
    {
        return 0;
    }

    sub_000000014034F490(pUnit, 1);
    return 1;
}
