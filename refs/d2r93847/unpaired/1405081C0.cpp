// 0x00000001405081C0  Source/D2Game/Unit/PlayerList.cpp
// Based on Iblis-Codex PLAYERLIST_IterateCallback_InitializePlayerRelation (Source/D2Game/UNIT/PlayerList.cpp): links
// two players' relation lists, sends the relation packet, sets and sends both party states (in a party or not) and
// sends each of the player's relations to the other. D2R clears the first party state through 0x140507DD0.
struct D2GameStrc;
struct D2UnitStrc;

struct D2PlayerListStrc
{
    int nUnitGUID;                                   // +0x00
    unsigned short wFlags;                           // +0x04
    char _unk0x06[0x12];
    D2PlayerListStrc* pNext;                         // +0x18
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x88];
    D2PlayerListStrc* pPlayerList;                   // +0x88
};

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
void sub_00000001405077C0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001405077C0
void sub_000000014047DE90(D2UnitStrc* pTo, D2UnitStrc* pPlayer);   // 0x000000014047DE90
void sub_0000000140507DD0(D2UnitStrc* pPlayer, D2UnitStrc* pOther, int nState);   // 0x0000000140507DD0
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void sub_0000000140507CF0(D2UnitStrc* pTo, D2UnitStrc* pPlayer);   // 0x0000000140507CF0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void sub_000000014047DD50(D2UnitStrc* pTo, int nUnitGUID, int nOtherGUID, unsigned short wFlags);   // 0x000000014047DD50

// 0x00000001405081C0
void PLAYERLIST_IterateCallback_InitializePlayerRelation(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
#line 311 "D2Game\\src\\Unit\\PlayerList.cpp"
    const int nUnitGUID = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
    D2UnitStrc* pOther = (D2UnitStrc*)pArg;

    sub_00000001405077C0(pGame, pPlayer, pOther);
    sub_00000001405077C0(pGame, pOther, pPlayer);
    sub_000000014047DE90(pOther, pPlayer);
    sub_0000000140507DD0(pPlayer, pOther, 0);
    sub_0000000140507DD0(pOther, pPlayer, SUNIT_GetPartyId(pPlayer) != 0xFFFF);
    sub_0000000140507CF0(pOther, pPlayer);
    sub_0000000140507CF0(pPlayer, pOther);

    for (D2PlayerListStrc* pPlayerList = UNITS_GetPlayerData(pPlayer)->pPlayerList; pPlayerList; pPlayerList = pPlayerList->pNext)
    {
        sub_000000014047DD50(pOther, nUnitGUID, pPlayerList->nUnitGUID, pPlayerList->wFlags);
    }
}
