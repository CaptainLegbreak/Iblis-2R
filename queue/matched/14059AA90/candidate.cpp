extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    char unk0x08[0x124 - 0x08];
    unsigned int dwFlagEx;                  // 0x124
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x000000014006D0B0
struct sub_00000001407B2D20_Pipe;
struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400987B0();   // 0x00000001400987B0
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the caller tests the int it returns

static inline bool IsTown_14059AA90(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

struct D2GlobalStateStrc
{
    char unk0x00[0x6728];
    int nSetting_6740;                           // 0x6740
};
D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880

// Whether the attack effect may show for the unit on the target: the target must be attackable (flag 4, accepted by
// 0x14006D0B0) outside town; then either the setting is on and the unit is the local player, or, when asked for
// the hostile check, by the game's mode and the unit's type.
// 0x000000014059AA90
bool sub_000000014059AA90(D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag)
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    bool bSelf = pUnit == pPlayer;
    if (!pTarget || !(pTarget->dwFlagEx & 4))
        return false;
    if (!sub_000000014006D0B0(pPlayer, pTarget, -1))
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (pRoom && IsTown_14059AA90(pRoom->data->level->id))
        return false;
    if (!bFlag)
    {
        if (sub_00000001407B2D20((sub_00000001407B2D20_Pipe*)sub_00000001400987B0()) && bSelf)
            return true;
        // non-original: compiler barrier, keeps the original order of the statements around it
        _ReadWriteBarrier();
        return false;
    }
    int nMode = sub_00000001407EA880()->nSetting_6740;
    if (!nMode)
        return false;
    unsigned int nType = 6;
    if (pUnit)
        nType = pUnit->dwUnitType;
    switch (nMode)
    {
    case 1:
    case 2:
    case 3:
        if (!bSelf)
            return false;
        break;
    case 4:
        if (nType == 1)
        {
            if (!pUnit)
                return false;
            if (pUnit->dwFlagEx & 0x200)
                return true;
            // non-original: two compiler barriers, which keep this return apart from the other one
            _ReadWriteBarrier();
            // non-original: compiler barrier, keeps the original order of the statements around it
            _ReadWriteBarrier();
            return false;
        }
        break;
    }
    if (nType > 1)
        return false;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    return true;
}
