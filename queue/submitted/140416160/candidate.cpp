// Ends a player's place in a hostility pair: refreshes the relations between the unit and both players of the pair, tells the second
// player when the unit is in the pair's party, updates both players' views and passes the unit on.

struct D2UnitStrc;
struct Client_140416160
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
    Client_140416160* pPlayerData;          // 0x10
    char unk0x18[0xD8 - 0x18];
    void* pUnkD8;                       // 0xD8
};
struct Game_14041B130;
struct Pair_140416160
{
    D2UnitStrc* pFirst;                     // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    unsigned short nParty;                  // 0x10
};
unsigned short PartyId(void* pUnkD8, D2UnitStrc* pUnit);   // 0x000000014037E960
void sub_000000014037EBD0(Game_14041B130* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x000000014037EBD0
void sub_0000000140416060(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140416060
void sub_0000000140415D50(void* pClient, int nUnitId, int nMessage);   // 0x0000000140415D50
void sub_000000014037EF20(D2UnitStrc*, D2UnitStrc*);   // 0x000000014037EF20
void sub_000000014035EC40(Game_14041B130* pGame, D2UnitStrc* pUnit);   // 0x000000014035EC40

inline unsigned short Party_140416160(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return PartyId(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}
inline int Id_140416160(D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}
inline void* ClientOf_140416160(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// 0x0000000140416160
void sub_0000000140416160(Game_14041B130* pGame, D2UnitStrc* pUnit, Pair_140416160* pPair)
{
    const unsigned short nParty = Party_140416160(pUnit);
    sub_000000014037EBD0(pGame, pUnit, pPair->pFirst);
    sub_000000014037EBD0(pGame, pPair->pFirst, pUnit);
    sub_000000014037EBD0(pGame, pUnit, pPair->pSecond);
    sub_000000014037EBD0(pGame, pPair->pSecond, pUnit);
    sub_0000000140416060(pUnit, pPair->pFirst);
    sub_0000000140416060(pUnit, pPair->pSecond);
    if (nParty == pPair->nParty && nParty != 0xFFFF && pUnit != pPair->pSecond)
        sub_0000000140415D50(ClientOf_140416160(pUnit), Id_140416160(pPair->pSecond), 7);
    sub_000000014037EF20(pUnit, pPair->pFirst);
    sub_000000014037EF20(pUnit, pPair->pSecond);
    sub_000000014035EC40(pGame, pUnit);
}
