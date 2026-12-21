#include "D2Assert.h"
// Full actual93847 source5F0B30 and Codex a3q5.cpp quest kill-state callback.
struct D2UnitStrc{int dwUnitType,cls,dwUnitId;char padC[0x158-0xC];D2UnitStrc*pListNext;};
struct D2QuestDataStrc{int id;char pad4[0x20-4];int nLastKilledMonsterGUID;char pad24[0x310-0x24];D2QuestDataStrc*next;};
struct D2QuestControlStrc{D2QuestDataStrc*pFirst;};
struct D2GameStrc{char pad0[0x106];unsigned char nItemsTxtVersion;char pad107[0x21D8-0x107];D2QuestControlStrc*quests;char pad21E0[0x50];D2UnitStrc*pPlayerList[128];D2UnitStrc*pMonsterList[128];D2UnitStrc*pObjectList[128];D2UnitStrc*pItemList[128];D2UnitStrc*pMissileList[128];};
struct D2LevelStrc{char pad0[0x1F8];int nLevelId;};
struct D2DrlgRoomStrc{char pad0[0x90];D2LevelStrc*pLevel;};
struct D2ActiveRoomStrc{D2ActiveRoomStrc**ppRoomList;char pad8[0x10];D2DrlgRoomStrc*pDrlgRoom;char pad20[0x20];int nNumRooms;};
struct D2BitBufferStrc{unsigned char*pBuffer;};
D2BitBufferStrc* PlayerFlags(D2GameStrc*,D2UnitStrc*); // 0x000000014030DF30
// iblis: differs actual typed gameplay prefix and questflag pointer result have the same physical ABI as canonical aliases.
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
unsigned char ActNo(unsigned char,int); // 0x00000001402593D0
// Full known gameplay caller establishes actual version/level roles and byte act result; callee remains opaque.
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc*r){if(!r)return 0;return r->pDrlgRoom->pLevel->nLevelId;}
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc*g,int id){if(!g->quests)return nullptr;for(auto q=g->quests->pFirst;q;q=q->next)if(q->id==id)return q;return nullptr;}
static const unsigned masks[8]={1,2,4,8,16,32,64,128};
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc*r,int q,int st){D2_ASSERT(r);int bit=st+16*q;return(r->pBuffer[bit>>3]&masks[bit&7])!=0;}
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc*r,int q,int st){D2_ASSERT(r);int bit=st+16*q;r->pBuffer[bit>>3]|=masks[bit&7];}
// Actual inline93847 1402EFDE0 helper, count-before-list publication.
inline void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc*r,D2ActiveRoomStrc***list,int*count){*count=r->nNumRooms;*list=r->ppRoomList;}
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int,D2GameStrc*,unsigned);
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



inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*g,int type,unsigned id){D2_ASSERT(g);auto list=sub_0000000140377260(type,g,id);if(list)for(auto u=*list;u;u=u->pListNext)if((unsigned)u->dwUnitId==id)return u;return nullptr;}
// 0x000000014043D9E0
int ACT3Q5_UnitIterate_UpdateQuestStateAfterMonsterKill(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2BitBufferStrc* pQuestFlags = PlayerFlags(pGame,pUnit);
    D2ActiveRoomStrc* pPlayerRoom = UNITS_GetRoom(pUnit);
    if (!pPlayerRoom)
    {
        return 0;
    }

    if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 21, 4))
    {
        return 0;
    }

    if (ActNo(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pPlayerRoom)) != 2)
    {
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 19);
    D2UnitStrc* pMonster = SUNIT_GetServerUnit(pGame, 1, pQuestData->nLastKilledMonsterGUID);
    if (!pMonster)
    {
        return 0;
    }

    D2ActiveRoomStrc* pMonsterRoom = UNITS_GetRoom(pMonster);
    if (!pMonsterRoom)
    {
        return 0;
    }

    int bInRange = 0;
    if (pPlayerRoom == pMonsterRoom)
    {
        bInRange = 1;
    }
    else
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        D2_ASSERT(pRoom);

        D2ActiveRoomStrc** ppRoomList;
        int nRooms;
        DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRoomList, &nRooms);
        for (unsigned int i = 0; i < nRooms; ++i)
        {
            if (ppRoomList[i] == pMonsterRoom)
            {
                bInRange = 1;
                break;
            }
        }
    }

    if (bInRange)
    {
        // Actual Codex a3q5.cpp005BAE20 uses two separate setters in its if/else arms.
        if(QUESTRECORD_GetQuestState(pQuestFlags,18,0)) QUESTRECORD_SetQuestState(pQuestFlags,21,0);
        else QUESTRECORD_SetQuestState(pQuestFlags,21,4);
        QUESTRECORD_SetQuestState(pQuestFlags, 21, 13);
    }

    return 0;
}
