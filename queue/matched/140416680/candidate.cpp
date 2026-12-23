#include "D2Assert.h"

struct Game_14041B130;

struct PlayerData_140416680
{
    char pad000[0xF0];
    void* pClient;                          // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int unk0x04;                            // 0x04
    int id;                                 // 0x08
    char pad0C[0x04];
    PlayerData_140416680* pPlayerData;      // 0x10
};

// The relation record between two players.
struct Node_14037F410
{
    unsigned nUnitId;                       // 0x00
    char unk0x04[0x10 - 0x04];
    union
    {
        unsigned short wFlags;
        int nFlags;                         // 0x10
    };
};
Node_14037F410* sub_000000014037EA50(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x000000014037EA50
void sub_000000014037EBD0(Game_14041B130* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x000000014037EBD0
void sub_000000014037EF20(D2UnitStrc*, D2UnitStrc*);   // 0x000000014037EF20
void sub_0000000140415D50(void* pClient, int nUnitId, int nMessage);   // 0x0000000140415D50

static inline void* GetClient_140416680(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// Links two players both ways, marks the relation (4 on the first, 2 on the second) when it is new,
// tells the second player's client (message 5) and refreshes both; returns false when it cannot.
// 0x0000000140416680
bool sub_0000000140416680(Game_14041B130* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther, int bSkip)
{
    if (bSkip)
        return false;

    // The callee never reads its game (LTCG dropped it), so the second link passes null.
    sub_000000014037EBD0(pGame, pUnit, pOther);
    sub_000000014037EBD0(nullptr, pOther, pUnit);
    Node_14037F410* pNode = sub_000000014037EA50(pUnit, pOther);
    if (pUnit == pOther || (pNode && pNode->wFlags))
    {
        sub_000000014037EF20(pUnit, pOther);
        sub_000000014037EF20(pOther, pUnit);
        return false;
    }

    pNode = sub_000000014037EA50(pUnit, pOther);
    if (pNode)
        pNode->nFlags = 4;
    pNode = sub_000000014037EA50(pOther, pUnit);
    if (pNode)
        pNode->nFlags = 2;

    int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->id;
    sub_0000000140415D50(GetClient_140416680(pOther), nUnitId, 5);
    sub_000000014037EF20(pUnit, pOther);
    sub_000000014037EF20(pOther, pUnit);
    return true;
}
