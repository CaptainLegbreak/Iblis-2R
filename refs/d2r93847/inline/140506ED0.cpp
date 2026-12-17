// 0x0000000140506ED0  Source/D2Game/Unit/Party.cpp
// Based on Iblis-Codex PARTY_IteratePartyMembers (Source/D2Game/UNIT/Party.cpp): calls the callback for every member
// of the party with that id. D2R asserts each member exists.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2PartyNodeStrc
{
    int nUnitGUID;                                   // +0x00
    char _unk0x04[0x4];
    D2PartyNodeStrc* pNext;                          // +0x08
};

struct D2PartyStrc
{
    short nPartyId;                                  // +0x00
    char _unk0x02[0x6];
    D2PartyNodeStrc* pPartyNodes;                    // +0x08
    D2PartyStrc* pNext;                              // +0x10
};

struct D2PartyControlStrc
{
    char _unk0x00[0x8];
    D2PartyStrc* pParties;                           // +0x08
};

struct D2GameStrc
{
    char _unk0x0000[0x5660];
    D2PartyControlStrc* hParty;                      // +0x5660
};

typedef void (*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80

// 0x0000000140506ED0
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs)
{
    D2PartyControlStrc* pPartyControl = pGame->hParty;
#line 207 "D2Game\\src\\Unit\\Party.cpp"
    D2_ASSERT(pPartyControl);

    for (D2PartyStrc* pParty = pPartyControl->pParties; pParty; pParty = pParty->pNext)
    {
        if ((unsigned short)pParty->nPartyId == nPartyId)
        {
            if (nPartyId != 0xFFFF)
            {
                for (D2PartyNodeStrc* pPartyNode = pParty->pPartyNodes; pPartyNode; pPartyNode = pPartyNode->pNext)
                {
                    D2UnitStrc* pPartyMember = SUNIT_GetServerUnit(pGame, 0, pPartyNode->nUnitGUID);
#line 431 "D2Game\\src\\Unit\\Party.cpp"
                    D2_ASSERT(pPartyMember);
                    if (pPartyMember)
                    {
                        pCallback(pGame, pPartyMember, pArgs);
                    }
                }
            }
            return;
        }
    }
}
