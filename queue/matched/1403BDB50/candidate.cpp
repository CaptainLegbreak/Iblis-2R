// Ends a player's place in a hostility pair: refreshes the relations between the unit and both players of the pair, tells the second
// player when the unit is in the pair's party, updates both players' views and passes the unit on.

struct D2UnitStrc;
struct Client_1403BDB50
{
    char unk0x00[0xF0];
    void* pClient;                          // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                           // 0x08
    int dwMode;                             // 0x0C
    Client_1403BDB50* pPlayerData;          // 0x10
    char unk0x18[0xD8 - 0x18];
    void* pUnkD8;                       // 0xD8
};
struct Game_1403C2B40;
struct Pair_1403BDB50
{
    D2UnitStrc* pFirst;                     // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    unsigned short nParty;                  // 0x10
};
unsigned short PartyId(void* pUnkD8, D2UnitStrc* pUnit);   // 0x00000001403330E0
void sub_0000000140333350(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140333350
void sub_00000001403BDA50(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001403BDA50
void sub_00000001403BD740(void* pClient, int nUnitId, int nMessage);   // 0x00000001403BD740
void sub_00000001403336A0(D2UnitStrc*, D2UnitStrc*);   // 0x00000001403336A0
void sub_00000001403139F0(Game_1403C2B40* pGame, D2UnitStrc* pUnit);   // 0x00000001403139F0

inline unsigned short Party_1403BDB50(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return PartyId(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}
inline int Id_1403BDB50(D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}
inline void* ClientOf_1403BDB50(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// 0x00000001403BDB50
void sub_00000001403BDB50(Game_1403C2B40* pGame, D2UnitStrc* pUnit, Pair_1403BDB50* pPair)
{
    const unsigned short nParty = Party_1403BDB50(pUnit);
    sub_0000000140333350(pGame, pUnit, pPair->pFirst);
    sub_0000000140333350(pGame, pPair->pFirst, pUnit);
    sub_0000000140333350(pGame, pUnit, pPair->pSecond);
    sub_0000000140333350(pGame, pPair->pSecond, pUnit);
    sub_00000001403BDA50(pUnit, pPair->pFirst);
    sub_00000001403BDA50(pUnit, pPair->pSecond);
    if (nParty == pPair->nParty && nParty != 0xFFFF && pUnit != pPair->pSecond)
        sub_00000001403BD740(ClientOf_1403BDB50(pUnit), Id_1403BDB50(pPair->pSecond), 7);
    sub_00000001403336A0(pUnit, pPair->pFirst);
    sub_00000001403336A0(pUnit, pPair->pSecond);
    sub_00000001403139F0(pGame, pUnit);
}
