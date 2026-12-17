// SUnit.cpp (D2MOO SUNIT_GetClientFromPlayer): the player's client (player data +0xF0); null for no unit or a
// non-player.

struct D2UnitStrc;
struct D2ClientStrc;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                           // +0xF0
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240

// 0x000000014048FDE0
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (pPlayer && UNITS_GetUnitType(pPlayer) == 0)
        return UNITS_GetPlayerData(pPlayer)->pClient;
    return nullptr;
}
