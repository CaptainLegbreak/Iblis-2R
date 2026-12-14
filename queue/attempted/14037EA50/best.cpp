#include "D2Assert.h"
// Finds the player's list node whose id is the other unit's id (-1 for none); a player never finds itself.

struct Node_14037EA50
{
    int nUnitId;                            // 0x00
    char unk0x04[0x18 - 0x04];
    Node_14037EA50* pNext;                  // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0x88];
    Node_14037EA50* pList;                  // 0x88
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x08 - 0x04];
    int dwUnitId;                           // 0x08
    char unk0x0C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};

// 0x000000014037EA50
Node_14037EA50* sub_000000014037EA50(D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pPlayerData = pPlayer->pPlayerData;
    int nUnitId = -1;
    if (pOther)
        nUnitId = pOther->dwUnitId;
    if (pPlayer != pOther)
    {
        for (Node_14037EA50* pNode = pPlayerData->pList; pNode; pNode = pNode->pNext)
        {
            if (pNode->nUnitId == nUnitId)
                return pNode;
        }
    }
    return nullptr;
}
