#include "D2Assert.h"
// Adapted from Iblis-Codex ACT3Q1_StatusFilterCallback (1.14d, Source/D2Game/Quests/a3q1.cpp) and D2MOO (MIT).
struct D2GameStrc;
struct D2UnitStrc {unsigned type;char gap[0xD4];D2GameStrc* game;};
struct D2Level {char gap[0x1F8];int id;};struct D2RoomEx {char gap[0x90];D2Level* level;};struct D2ActiveRoomStrc {char gap[0x18];D2RoomEx* ex;};
struct D2BitBufferStrc {unsigned char* pBuffer;};

struct D2GameStrc
{
    char _unk0x000[0x101];
    unsigned char nGameType;                         // +0x101
    char _unk0x102[0x4];
    unsigned char nItemsTxtVersion;                          // +0x106
};

struct D2Act3Quest1Strc
{
    char _unk0x00[0x2];
    unsigned char bTomeActive;                       // +0x02
    char _unk0x03[0x1];
    unsigned char bTomeAcquired;                     // +0x04
    char _unk0x05[0x3];
    int nTomesInGame;                                // +0x08
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0x2];
    unsigned char nInitNo;                            // +0x14
    char _unk0x15[0xB];
    D2Act3Quest1Strc tQuestDataEx;                   // +0x20
};

typedef int(*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit);

__forceinline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc*r){return r->ex->level->id;}
__forceinline int BITMANIP_GetBitState(unsigned char*p,int bit){return p[bit>>3]&(1u<<(bit&7));}
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc*b,int q,int state){D2_ASSERT(b);return BITMANIP_GetBitState(b->pBuffer,state+16*q)!=0;}
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Unit;struct Game;
void* GetPlayerData(Unit*); // 0x000000014027D6D0
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450
__forceinline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc*g,D2UnitStrc*u,unsigned code){unsigned char diff=*(unsigned char*)((char*)g+0x104);void* inventory=GetPlayerData(reinterpret_cast<Unit*>(u));return static_cast<D2UnitStrc*>(((void*)ITEMS_FindQuestItemInInventory((Inventory*)inventory, static_cast<int>(code), diff)));}
unsigned short PartyId(void*,D2UnitStrc*); // 0x000000014037E960
__forceinline unsigned short SUNIT_GetPartyId(D2UnitStrc*u){if(u){auto g=u->game;if(g&&u->type==0)return PartyId(g,u);}return 0xFFFF;}
void IterateParty(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x000000014037E200
void sub_00000001405EC1F0(Game* pGame, Unit* pUnit);   // 0x00000001404385F0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId); // 0x00000001402593D0

static __forceinline unsigned char QUESTS_GetActNoFromLevelId(D2GameStrc* pGame, int nLevelId)
{
    return DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, nLevelId);
}

// 0x0000000140438660
bool ACT3Q1_StatusFilterCallback(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus)
{
    if (!QUESTRECORD_GetQuestState(pFlags, 15, 0))
    {
        *pStatus = 0;
        return true;
    }

    if (QUESTRECORD_GetQuestState(pFlags, 17, 0))
    {
        if (QUESTRECORD_GetQuestState(pFlags,17,13)){*pStatus=13;}else{*pStatus=11;}
        return true;
    }

    *pStatus = 0;
    if (ITEMS_FindQuestItem(pQuest->pGame, pPlayer, ' bbb'))
    {
        *pStatus = 2;
        return true;
    }

    D2Act3Quest1Strc* pQuestDataEx = &pQuest->tQuestDataEx;
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer);
    if (nPartyId != 0xFFFF)
    {
        pQuestDataEx->bTomeAcquired = 0;
        // Explicit Win64 callback entry adaptation: actual verified callback is void(Game*,Unit*), dispatcher source ignores callback return.
        IterateParty(pQuest->pGame, nPartyId, reinterpret_cast<PartyCallbackFunction>(sub_00000001405EC1F0), nullptr);
        if (pQuestDataEx->bTomeAcquired)
        {
            *pStatus = 2;
            return true;
        }
    }

    if (pQuest->bNotIntro)
    {
        if (pQuest->nInitNo <= 3)
        {
            *pStatus = 1;
            if (pQuestDataEx->bTomeActive == 1 && !pQuestDataEx->nTomesInGame)
            {
                *pStatus = (pQuest->pGame->nGameType != 3) + 8;
                return true;
            }
        }
        else
        {
            *pStatus = 12;
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
            if (pRoom && QUESTS_GetActNoFromLevelId(pQuest->pGame, DUNGEON_GetLevelIdFromRoom(pRoom)) == 2 && pQuestDataEx->nTomesInGame)
            {
                *pStatus = 1;
                return true;
            }
        }
    }

    return true;
}
