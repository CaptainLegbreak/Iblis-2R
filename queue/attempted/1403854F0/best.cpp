#include "D2Assert.h"

struct D2ClientStrc;

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int dwMode;                             // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0xD8 - 0x18];
    struct D2GameStrc* pGame;               // 0x0D8
    char unk0x0E0[0x158 - 0xE0];
    D2UnitStrc* pListNext;                  // 0x158
};

struct PartyMember_1403854F0
{
    unsigned int nUnitId;                   // 0x00
    PartyMember_1403854F0* pNext;           // 0x08
};

struct Party_1403854F0
{
    unsigned short nPartyId;                // 0x00
    PartyMember_1403854F0* pMembers;        // 0x08
    Party_1403854F0* pNext;                 // 0x10
};

struct PartyControl_1403854F0
{
    void* p00;                              // 0x00
    Party_1403854F0* pFirst;                // 0x08
};

struct D2GameStrc
{
    char unk0x0000[0x170];
    int dwGameFrame;                        // 0x0170
    char unk0x0174[0x5660 - 0x174];
    PartyControl_1403854F0* pPartyControl;  // 0x5660
};

unsigned short sub_000000014037E960(void* pGame, D2UnitStrc* pPlayer);   // 0x000000014037E960
void sub_000000014035CBC0(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x000000014035CBC0
void sub_0000000140364EA0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140364EA0
void sub_0000000140336310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pArg5, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310

// The verified body of 0x140377260, kept in this unit so that the compiler sees which registers it leaves alone.
struct GameUnitLists_140377260
{
    char unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    GameUnitLists_140377260* pLists = (GameUnitLists_140377260*)pGame;
    switch (nUnitType)
    {
    case 0:
        return &pLists->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pLists->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pLists->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pLists->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pLists->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (ppList)
    {
        for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->dwUnitId == nUnitId)
                return pUnit;
        }
    }
    return nullptr;
}

inline D2ClientStrc* PLAYER_GetClient(D2UnitStrc* pPlayer)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return nullptr;
    return pPlayer->pPlayerData->pClient;
}

inline Party_1403854F0* PARTY_GetParty(D2GameStrc* pGame, unsigned short nPartyId)
{
    PartyControl_1403854F0* pControl = pGame->pPartyControl;
    D2_ASSERT(pControl);
    for (Party_1403854F0* pParty = pControl->pFirst; pParty; pParty = pParty->pNext)
    {
        if (pParty->nPartyId == nPartyId)
            return pParty;
    }
    return nullptr;
}

inline void PARTY_SynchronizeWithClient(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ClientStrc* pClient = PLAYER_GetClient(pUnit);
    if (!pUnit || !pUnit->pGame || pUnit->dwUnitType != 0)
        return;
    unsigned short nPartyId = sub_000000014037E960(pUnit->pGame, pUnit);
    if (nPartyId == 0xFFFF)
        return;
    Party_1403854F0* pParty = PARTY_GetParty(pGame, nPartyId);
    if (!pParty)
        return;
    for (PartyMember_1403854F0* pMember = pParty->pMembers; pMember; pMember = pMember->pNext)
    {
        D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pGame, 0, pMember->nUnitId);
        if (pPlayer && pPlayer != pUnit)
            sub_000000014035CBC0(pClient, pPlayer);
    }
}

// PLRMODE_EventSynchronizePartyAndPets (Iblis-Codex): sends a player its party, updates its pets and sets the next one.
// 0x00000001403854F0
void sub_00000001403854F0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    PARTY_SynchronizeWithClient(pGame, pUnit);
    sub_0000000140364EA0(pGame, pUnit);
    sub_0000000140336310(pGame, pUnit, 11, pGame->dwGameFrame + 30, nullptr, 0, 0, 0);
}
