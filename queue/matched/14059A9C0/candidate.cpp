// Whether the local player may act on a unit: yes when 0x14059AA90 says so; otherwise only for the player itself, a
// unit with flag 4 that 0x14006D0B0 accepts, outside town, with the setting from 0x1400987B0 on.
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
bool sub_000000014059AA90(D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag);   // 0x000000014059AA90
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x000000014006D0B0
struct sub_00000001407B2D20_Pipe;
struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400987B0();   // 0x00000001400987B0
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the caller tests the int it returns

static inline bool IsTown_14059A9C0(int nLevelId)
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

// 0x000000014059A9C0
bool sub_000000014059A9C0(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!sub_000000014059AA90(pUnit, pTarget, true))
    {
        D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
        bool bSelf = pUnit == pPlayer;
        if (!pTarget || !(pTarget->dwFlagEx & 4))
            return false;
        if (!sub_000000014006D0B0(pPlayer, pTarget, -1))
            return false;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (pRoom && IsTown_14059A9C0(pRoom->data->level->id))
            return false;
        if (!sub_00000001407B2D20((sub_00000001407B2D20_Pipe*)sub_00000001400987B0()) || !bSelf)
            return false;
    }
    return true;
}
