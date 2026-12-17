// 0x000000014048E480  Source/D2Game/Unit/SUnit.cpp
// Based on Iblis-Codex SUNIT_GetPartyId (Source/D2Game/UNIT/SUnit.cpp): a player's party id, or -1.
struct D2GameStrc;

struct D2UnitStrc
{
    char _unk0x00[0xD8];
    D2GameStrc* pGame;                               // +0xD8
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned short PARTY_GetPartyIdForUnitOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140506D40

// 0x000000014048E480
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer)
{
    if (pPlayer)
    {
        D2GameStrc* pGame = pPlayer->pGame;
        if (pGame && UNITS_GetUnitType(pPlayer) == 0)
        {
            return PARTY_GetPartyIdForUnitOwner(pGame, pPlayer);
        }
    }

    return -1;
}
