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
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_0000000140076D10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x0000000140076D10
struct sub_0000000140823E40_Pipe;
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A9380();   // 0x00000001400A9380
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs the caller tests the int it returns

static inline bool IsTown_140609940(int nLevelId)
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
    char unk0x00[0x6740];
    int nSetting_6740;                           // 0x6740
};
D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30

// Whether the attack effect may show for the unit on the target: the target must be attackable (flag 4, accepted by
// 0x140076D10) outside town; then either the setting is on and the unit is the local player, or, when asked for
// the hostile check, by the game's mode and the unit's type.
// 0x0000000140609940
bool sub_0000000140609940(D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag)
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    bool bSelf = pUnit == pPlayer;
    if (!pTarget || !(pTarget->dwFlagEx & 4))
        return false;
    if (!sub_0000000140076D10(pPlayer, pTarget, -1))
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (pRoom && IsTown_140609940(pRoom->data->level->id))
        return false;
    if (!bFlag)
    {
        if (sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_00000001400A9380()) && bSelf)
            return true;
        // non-original: compiler barrier, keeps the original order of the statements around it
        _ReadWriteBarrier();
        return false;
    }
    int nMode = sub_000000014085BA30()->nSetting_6740;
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
