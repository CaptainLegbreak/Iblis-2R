#include "D2Assert.h"

typedef unsigned char uint8_t;
struct D2ClientStrc
{
    char unk0x00[0x0E];
    uint8_t nFlags;                         // 0x0E
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char unk0x0C[0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2GameStrc
{
    char unk0x00[0x5658];
    unsigned int dwGameFlags;               // 0x5658
};

struct Game;
struct Unit;
int UpdateQuest(Game*, Unit*, Unit*, short, int); // 0x1403BD860
void sub_00000001403BD740(void* pClient, int nUnitId, int nMessage);   // 0x00000001403BD740

inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

// Amazon, Sorceress and Assassin.
inline bool IsFemale_1403BD900(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwClassId)
    {
    case 0:
    case 1:
    case 6:
        return true;
    }
    return false;
}

// When the player's client has flag 4, runs 0x1403BD860 and tells the other player's client about the
// unit, with a mode picked by character class (Amazon, Sorceress, Assassin or the rest) and the flag.
// 0x00000001403BD900
bool sub_00000001403BD900(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther, int bFlag)
{
    if (!(GetClient(pUnit)->nFlags & 4))
        return false;
    D2_ASSERT(pGame->dwGameFlags & 0x800);
    UpdateQuest((Game*)pGame, (Unit*)pUnit, (Unit*)pOther, 1, bFlag);
    int nMode = IsFemale_1403BD900(pUnit) ? (bFlag ? 2 : 0xB) : (bFlag ? 1 : 0xA);
    int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->id;
    sub_00000001403BD740(GetClient(pOther), nUnitId, nMode);
    return true;
}
