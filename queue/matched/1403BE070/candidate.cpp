#include "D2Assert.h"

struct Game_1403C2B40;

struct PlayerData_1403BE070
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
    PlayerData_1403BE070* pPlayerData;      // 0x10
};

// The relation record between two players.
struct Node_140333B90
{
    unsigned nUnitId;                       // 0x00
    char unk0x04[0x10 - 0x04];
    union
    {
        unsigned short wFlags;
        int nFlags;                         // 0x10
    };
};
Node_140333B90* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0
void sub_0000000140333350(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140333350
void sub_00000001403336A0(D2UnitStrc*, D2UnitStrc*);   // 0x00000001403336A0
void sub_00000001403BD740(void* pClient, int nUnitId, int nMessage);   // 0x00000001403BD740

static inline void* GetClient_1403BE070(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// Links two players both ways, marks the relation (4 on the first, 2 on the second) when it is new,
// tells the second player's client (message 5) and refreshes both; returns false when it cannot.
// 0x00000001403BE070
bool sub_00000001403BE070(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther, int bSkip)
{
    if (bSkip)
        return false;

    // The callee never reads its game (LTCG dropped it), so the second link passes null.
    sub_0000000140333350(pGame, pUnit, pOther);
    sub_0000000140333350(nullptr, pOther, pUnit);
    Node_140333B90* pNode = sub_00000001403331D0(pUnit, pOther);
    if (pUnit == pOther || (pNode && pNode->wFlags))
    {
        sub_00000001403336A0(pUnit, pOther);
        sub_00000001403336A0(pOther, pUnit);
        return false;
    }

    pNode = sub_00000001403331D0(pUnit, pOther);
    if (pNode)
        pNode->nFlags = 4;
    pNode = sub_00000001403331D0(pOther, pUnit);
    if (pNode)
        pNode->nFlags = 2;

    int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->id;
    sub_00000001403BD740(GetClient_1403BE070(pOther), nUnitId, 5);
    sub_00000001403336A0(pUnit, pOther);
    sub_00000001403336A0(pOther, pUnit);
    return true;
}
