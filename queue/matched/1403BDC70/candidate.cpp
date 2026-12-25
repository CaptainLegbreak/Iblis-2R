// iblis: std:c++17
#include <new>
// Answers a party invitation, after Iblis-Codex's PARTY_AddPlayerToParty (Source/D2Game/UNIT/Party.cpp).
#include "D2Assert.h"
#include <string.h>

struct HeapInit_14075F1C0;
struct IAllocator_415AEB00;

struct D2GameStrc;
struct Node_140333B90
{
    unsigned nUnitId;                       // 0x00
    char unk0x04[0x10 - 0x04];
    unsigned short unk0x10;                 // 0x10
    char unk0x12[0x18 - 0x12];
    Node_140333B90* pNext;                  // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    void* pClient;                          // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0xC0];
    void* pUnkD8;                           // 0x0D8
    char unk0x0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2PartyNodeStrc
{
    int nUnitGUID;                          // 0x00
    char unk0x04[0x4];
    D2PartyNodeStrc* pNext;                 // 0x08
};
struct D2PartyStrc
{
    unsigned short nPartyId;                // 0x00
    char unk0x02[0x6];
    D2PartyNodeStrc* pPartyNodes;           // 0x08
    D2PartyStrc* pNext;                     // 0x10
};
struct D2PartyControlStrc
{
    unsigned short nNextId;                 // 0x00
    char unk0x02[0x6];
    D2PartyStrc* pFirst;                    // 0x08
};
struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char unk0x3630[0x2030];
    D2PartyControlStrc* pPartyControl;      // 0x5660
};
struct Allocator_140332860
{
    virtual void Slot00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);   // 0x08
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);              // 0x20
};

extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Game_1403C2B40;
void sub_00000001403139F0(Game_1403C2B40* pGame, D2UnitStrc* pUnit);   // 0x00000001403139F0
int sub_00000001403F7450(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001403F7450
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

inline void* FOG_Alloc(unsigned long long nSize)
{
    sub_000000014075F1C0();
    return reinterpret_cast<Allocator_140332860*>((char*)&allocator)->Alloc(nSize, 0x10);
}

unsigned short sub_00000001403330E0(void* pGame, D2UnitStrc* pUnit);   // 0x00000001403330E0
Node_140333B90* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0
void sub_0000000140333350(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x0000000140333350
int PARTY_AddPlayerToParty(D2GameStrc* pGame, unsigned short nPartyId, D2UnitStrc* pUnit);   // 0x0000000140332670
void sub_0000000140333A60(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140333A60
void D2GAME_PACKETS_SendPacket0x8B(D2UnitStrc*, D2UnitStrc*);   // 0x00000001403336A0
void sub_00000001403BD740(void* pClient, int nUnitId, int nMessage);   // 0x00000001403BD740

struct Pair_1403BDB50
{
    D2UnitStrc* pFirst;                     // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    unsigned short nParty;                  // 0x10
};
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
void sub_000000014032D800(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x000000014032D800
void sub_00000001403BDB50(Game_1403C2B40* pGame, D2UnitStrc* pUnit, Pair_1403BDB50* pPair);   // 0x00000001403BDB50

inline unsigned short UNITS_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline void* PLAYER_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline unsigned short PARTY_NewId(D2GameStrc* pGame)
{
    D2PartyControlStrc* pControl = pGame->pPartyControl;
    unsigned short nId = pControl->nNextId;
    if (nId < 3)
        nId = 3;
    int bFound;
    do
    {
        bFound = 0;
        for (D2PartyStrc* pParty = pControl->pFirst; pParty; pParty = pParty->pNext)
        {
            if (pParty->nPartyId == nId)
            {
                ++nId;
                if (nId < 3)
                    nId = 3;
                bFound = 1;
                break;
            }
        }
    } while (bFound);
    pControl->nNextId = nId + 1;
    return nId;
}

template <class T>
inline T* FOG_New()
{
    return new (FOG_Alloc(sizeof(T))) T();
}

inline unsigned short PARTY_Create(D2GameStrc* pGame)
{
    // non-original: the holder only sets the order in which the compiler gives out registers.
    struct PartyHolder { D2PartyStrc* p; } tHolder;
    tHolder.p = nullptr;
    D2PartyStrc* pParty = tHolder.p;
    D2PartyControlStrc* pControl = pGame->pPartyControl;
    D2_ASSERT(pControl);
    pParty = FOG_New<D2PartyStrc>();
    D2_ASSERT(pParty);
    pParty->nPartyId = PARTY_NewId(pGame);
    pParty->pNext = pControl->pFirst;
    pControl->pFirst = pParty;
    return pParty->nPartyId;
}

inline unsigned short PLAYERLIST_GetInviteState(D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    Node_140333B90* pNode = sub_00000001403331D0(pPlayer, pOther);
    if (pPlayer == pOther)
        return 1;
    if (pNode)
        return pNode->unk0x10;
    return 0;
}

// 0x00000001403BDC70
bool sub_00000001403BDC70(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther, int nUnused)
{
    if (nUnused)
        return false;
    unsigned short nPartyId = UNITS_GetPartyId(pOther);
    sub_0000000140333350(nullptr, pPlayer, pOther);
    sub_0000000140333350(nullptr, pOther, pPlayer);
    if (PLAYERLIST_GetInviteState(pPlayer, pOther) == 2)
    {
        if (nPartyId == 0xFFFF)
        {
            nPartyId = PARTY_Create(pGame);
            PARTY_AddPlayerToParty(pGame, nPartyId, pOther);
            PARTY_AddPlayerToParty(pGame, nPartyId, pPlayer);
            sub_0000000140333A60(pGame, pOther);
        }
        else
        {
            PARTY_AddPlayerToParty(pGame, nPartyId, pPlayer);
        }
        sub_0000000140333A60(pGame, pPlayer);
        sub_00000001403BD740(PLAYER_GetClient(pPlayer), UNITS_GetUnitId(pOther), 8);
        Pair_1403BDB50 tPair = {}; tPair.pFirst = pOther; tPair.pSecond = pPlayer; tPair.nParty = nPartyId;
        sub_000000014032D800(pGame, reinterpret_cast<PLAYERCALLBACK>(sub_00000001403BDB50), &tPair);
        return true;
    }
    D2GAME_PACKETS_SendPacket0x8B(pOther, pPlayer);
    D2GAME_PACKETS_SendPacket0x8B(pPlayer, pOther);
    return false;
}
