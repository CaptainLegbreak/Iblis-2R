#include "D2Assert.h"

struct D2UnitStrc;
struct PartyControl;
struct D2GameStrc
{
    char p00[0x170];
    int nFrame;                             // 0x170
    char p174[0x20BC];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
    char p3630[0x2030];
    PartyControl* pPartyControl;            // 0x5660
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char p00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct PartyMember
{
    unsigned int nUnitId;                   // 0x00
    PartyMember* pNext;                     // 0x08
};
struct Party
{
    unsigned short nPartyId;                // 0x00
    PartyMember* pMembers;                  // 0x08
    Party* pNext;                           // 0x10
};
struct PartyControl
{
    unsigned long long unk0;                // 0x00
    Party* pFirst;                          // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p18[0xC0];
    void* pUnkD8;                           // 0x0D8
    char pE0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
};
unsigned short PartyId(void* pUnkD8, D2UnitStrc* pUnit);   // 0x000000014037E960
void sub_000000014035CBC0(D2ClientStrc* pClient, D2UnitStrc* pUnit);   // 0x000000014035CBC0
void sub_0000000140364EA0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140364EA0
void sub_0000000140336310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pfn, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline D2ClientStrc* GetClient(D2UnitStrc* pPlayer)
{
    if (pPlayer && pPlayer->dwUnitType == 0)
        return pPlayer->pPlayerData->pClient;
    return nullptr;
}

inline unsigned short GetPartyId(D2UnitStrc* pPlayer)
{
    if (!pPlayer |\
| !pPlayer->pUnkD8 |\
| pPlayer->dwUnitType != 0) return -1; return PartyId(pPlayer->pUnkD8, pPlayer);
}

inline Party* FindParty(D2GameStrc* pGame, unsigned short nPartyId)
{
    PartyControl* pControl = pGame->pPartyControl;
    D2_ASSERT(pControl);
    for (Party* p = pControl->pFirst; p; p = p->pNext)
        if (p->nPartyId == nPartyId)
            return p;
    return nullptr;
}

inline void ForEach(D2GameStrc* pGame, unsigned short nPartyId, D2UnitStrc* pPlayer, D2ClientStrc* pClient)
{
    if (Party* pParty = FindParty(pGame, nPartyId))
        for (PartyMember* p = pParty->pMembers; p; p = p->pNext)
        {
            D2UnitStrc* pMember = FindUnit(pGame, 0, p->nUnitId);
            if (pMember && pMember != pPlayer)
                sub_000000014035CBC0(pClient, pMember);
        }
}
inline void SendParty(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pPlayer)
{
    const unsigned short nPartyId = GetPartyId(pPlayer);
    if (nPartyId != 0xFFFF)
        ForEach(pGame, nPartyId, pPlayer, pClient);
}
inline void SendParty2(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2ClientStrc* pClient)
{
    const unsigned short nPartyId = GetPartyId(pPlayer);
    if (nPartyId != 0xFFFF)
        ForEach(pGame, nPartyId, pPlayer, pClient);
}

// 0x00000001403854F0
void sub_00000001403854F0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2ClientStrc* pClient = GetClient(pPlayer);
    const unsigned short nPartyId = GetPartyId(pPlayer);
    if (nPartyId != 0xFFFF)
        ForEach(pGame, nPartyId, pPlayer, pClient);
    sub_0000000140364EA0(pGame, pPlayer);
    sub_0000000140336310(pGame, pPlayer, 11, pGame->nFrame + 30, nullptr, 0, 0, 0);
}
