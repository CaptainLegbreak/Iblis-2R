// Whether the local player may act on a unit: yes when 0x140609940 says so; otherwise only for the player itself, a
// unit with flag 4 that 0x140076D10 accepts, outside town, with the setting from 0x1400A9380 on.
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
bool sub_0000000140609940(D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bFlag);   // 0x0000000140609940
int sub_0000000140076D10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x0000000140076D10
struct sub_0000000140823E40_Pipe;
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A9380();   // 0x00000001400A9380
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs the caller tests the int it returns

static inline bool IsTown_140609870(int nLevelId)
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

// 0x0000000140609870
bool sub_0000000140609870(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (!sub_0000000140609940(pUnit, pTarget, true))
    {
        D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        bool bSelf = pUnit == pPlayer;
        if (!pTarget || !(pTarget->dwFlagEx & 4))
            return false;
        if (!sub_0000000140076D10(pPlayer, pTarget, -1))
            return false;
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (pRoom && IsTown_140609870(pRoom->data->level->id))
            return false;
        if (!sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_00000001400A9380()) || !bSelf)
            return false;
    }
    return true;
}
