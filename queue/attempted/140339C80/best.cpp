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

struct PartyMember_140339C80
{
    unsigned int nUnitId;                   // 0x00
    PartyMember_140339C80* pNext;           // 0x08
};

struct Party_140339C80
{
    unsigned short nPartyId;                // 0x00
    PartyMember_140339C80* pMembers;        // 0x08
    Party_140339C80* pNext;                 // 0x10
};

struct PartyControl_140339C80
{
    void* p00;                              // 0x00
    Party_140339C80* pFirst;                // 0x08
};

struct D2GameStrc
{
    char unk0x0000[0x170];
    int dwGameFrame;                        // 0x0170
    char unk0x0174[0x5660 - 0x174];
    PartyControl_140339C80* pPartyControl;  // 0x5660
};

unsigned short sub_00000001403330E0(void* pGame, D2UnitStrc* pPlayer);   // 0x00000001403330E0
void sub_0000000140311970(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x0000000140311970
void sub_0000000140319B20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140319B20
void sub_00000001402EC000(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pArg5, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000

// The verified body of 0x14032BC10, kept in this unit so that the compiler sees which registers it leaves alone.
struct GameUnitLists_14032BC10
{
    char unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// 0x000000014032BC10
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    GameUnitLists_14032BC10* pLists = (GameUnitLists_14032BC10*)pGame;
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
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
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

inline Party_140339C80* PARTY_GetParty(D2GameStrc* pGame, unsigned short nPartyId)
{
    PartyControl_140339C80* pControl = pGame->pPartyControl;
    D2_ASSERT(pControl);
    for (Party_140339C80* pParty = pControl->pFirst; pParty; pParty = pParty->pNext)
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
    unsigned short nPartyId = sub_00000001403330E0(pUnit->pGame, pUnit);
    if (nPartyId == 0xFFFF)
        return;
    Party_140339C80* pParty = PARTY_GetParty(pGame, nPartyId);
    if (!pParty)
        return;
    for (PartyMember_140339C80* pMember = pParty->pMembers; pMember; pMember = pMember->pNext)
    {
        D2UnitStrc* pPlayer = SUNIT_GetServerUnit(pGame, 0, pMember->nUnitId);
        if (pPlayer && pPlayer != pUnit)
            sub_0000000140311970(pClient, pPlayer);
    }
}

// PLRMODE_EventSynchronizePartyAndPets (Iblis-Codex): sends a player its party, updates its pets and sets the next one.
// 0x0000000140339C80
void sub_0000000140339C80(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    PARTY_SynchronizeWithClient(pGame, pUnit);
    sub_0000000140319B20(pGame, pUnit);
    sub_00000001402EC000(pGame, pUnit, 11, pGame->dwGameFrame + 30, nullptr, 0, 0, 0);
}
