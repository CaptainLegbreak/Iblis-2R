#include "D2Assert.h"
// ACT5Q2_SpawnRescuePortal: opens the rescue portal by a freed barbarian group and updates the quest state.
// Body from Iblis-Codex's ACT5Q2_SpawnRescuePortal (1.14d 0x005888D0, Source/D2Game/QUESTS/a5q2.cpp); D2R keeps the
// quest's own data inside D2QuestDataStrc (+0x20) and reads units through accessors.
struct D2UnitStrc {int type;unsigned classId;unsigned id;unsigned mode;char a[0x38-0x10];void* path;char b[0x160-0x40];D2UnitStrc* nextRoom;};
struct RoomEx {char pad[0x50];unsigned flags;};
struct D2ActiveRoomStrc {D2ActiveRoomStrc** adjacent;char a[0x10];RoomEx* ex;char b[0x20];int count;char c[0x64];D2UnitStrc* first;};
struct D2BitBufferStrc {unsigned char* pBuffer;};
struct QuestControl;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x6B];
    int dwGameFrame;                                 // +0x170
    char afterFrame[0x21D8-0x174];QuestControl* control;
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2Act5Quest2Strc
{
    char tPlayerGUIDs[0x84];                         // +0x00
    unsigned char bQualKehkActivated;                // +0x84
    unsigned char unused0x85;                        // +0x85
    unsigned char abWaveRescued[3];                // +0x86
    unsigned char pad0x89;                           // +0x89
    unsigned short pad0x8A;                          // +0x8A
    D2CoordStrc pCagePosition[3];                    // +0x8C
    int nBarbsInWaves;                             // +0xA4
    int nKilledWussies;                              // +0xA8
    int nFreedWussies;                               // +0xAC
    int nWussieGUIDs[3][5];                          // +0xB0
    int nPortalGUIDs[3];                             // +0xEC
    unsigned char bPortalSpawned[3];                 // +0xF8
    unsigned char pad0xFB;                           // +0xFB
    int nPortalUpdateInvocations[3];                 // +0xFC
    unsigned char bGroupDone[3];                     // +0x108
    unsigned char bChangeToSpecialObjectMode[3];     // +0x10B
    unsigned char bCageOpened[3];               // +0x10E
};

struct D2QuestDataStrc
{
    int id;                                          // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[3];unsigned char lastState;char _unk0x14[8];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest2Strc tAct5Quest2;                    // +0x20
    char tail[0x310-0x134];D2QuestDataStrc* next;
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

using QUESTUNITITERATE = int (*)(D2GameStrc*, D2UnitStrc*, void*);

struct QuestControl {D2QuestDataStrc* first;};
__declspec(noalias) D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x0000000140237CA0
__declspec(noalias) int UNITS_GetDistanceToOtherUnit(D2UnitStrc*,D2UnitStrc*); // 0x00000001402818C0
__declspec(noalias) D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
__declspec(noalias) D2UnitStrc* sub_000000014032B170(int,int,int,int,D2GameStrc*,D2ActiveRoomStrc*,unsigned short,int,int,void*); // 0x000000014032B170
// iblis: differs the definition views the object, game and room as void*; here they carry their real types
__declspec(noalias) void QUESTS_GetFreePosition(D2GameStrc*,D2ActiveRoomStrc*,D2CoordStrc*,int,int,D2ActiveRoomStrc**); // 0x000000014031FB80
__declspec(noalias) void EVENT_SetEvent(D2GameStrc*,D2UnitStrc*,int,unsigned int,int,int,int); // 0x00000001402EC310
__declspec(noalias) D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc*,D2UnitStrc*); // 0x00000001402C4E80
// iblis: differs the definition returns the quest flag buffer as void* from its own views of game and player
__declspec(noalias) D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x000000014032D5F0
__declspec(noalias) int StatusCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014033BD60
// iblis: differs passed as a unit iterator, whose signature has the third (unused) argument
__declspec(noalias) int PrimaryCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014033D260
// iblis: differs passed as a unit iterator, whose signature has the third (unused) argument
__declspec(noalias) int CompletionCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014033C620
// iblis: differs passed as a unit iterator, whose signature has the third (unused) argument
__declspec(noalias) int SoundCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014033D2F0
// iblis: differs passed as a unit iterator, whose signature has the third (unused) argument
// Real Codex/D2MOO quest lookup/group-index, room accessors, unit coordinates and quest record helpers.
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc*g,int id){if(!g->control)return nullptr;for(auto*q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
inline int sub_000000014054A6A0(D2QuestDataStrc*q,D2UnitStrc*u){int guid=-1;if(u)guid=(int)u->id;for(int i=0;i<3;++i)for(int j=0;j<5;++j)if(guid==q->tAct5Quest2.nWussieGUIDs[i][j])return i;return -1;}
inline void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc*r,D2ActiveRoomStrc***rooms,int*n){*n=r->count;*rooms=r->adjacent;}
inline D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc*r){D2_ASSERT(r);return r->first;}
inline D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc*u){return u?u->nextRoom:nullptr;}
inline int UNITS_GetUnitType(D2UnitStrc*u){return u?u->type:6;}
inline int UNITS_GetUnitClassId(D2UnitStrc*u,const char*,int){return u?(int)u->classId:-1;}
inline unsigned UNITS_GetUnitMode(const D2UnitStrc*u){return u?u->mode:0;}
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){if(!u)return -1;return (int)u->id;}
inline void UNITS_GetCoords(D2UnitStrc*u,D2CoordStrc*out){D2_ASSERT(u);D2_ASSERT(out);switch(u->type){case 2:case 4:case 5:*out=*(D2CoordStrc*)((char*)u->path+0x10);break;default:if(u->path){out->nX=*(unsigned short*)((char*)u->path+2);out->nY=*(unsigned short*)((char*)u->path+6);}else{out->nX=0;out->nY=0;}}}
inline void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc*r,int const& reset){if(r){if(reset)r->ex->flags&=~0x400000u;else r->ex->flags|=0x400000u;}}
inline void QUESTS_UnitIterate(D2QuestDataStrc*q,int state,D2UnitStrc*u,QUESTUNITITERATE cb,bool iterate){q->lastState=(unsigned char)state;if(iterate){D2_ASSERT(cb);SUNIT_IterateUnitsOfType(q->pGame,0,u,cb);}}
template<int Q,int N>inline int GetState(D2BitBufferStrc*b){D2_ASSERT(b);return (b->pBuffer[Q*2+N/8]&(1<<(N&7)))!=0;}
template<int Q,int N>inline void SetState(D2BitBufferStrc*b){D2_ASSERT(b);b->pBuffer[Q*2+N/8]|=(unsigned char)(1<<(N&7));}

template<class T> inline T ArgSame(T const& p) { return p; }
// 0x000000014033D380
void ACT5Q2_SpawnRescuePortal(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 32);
    if (!pQuestData)
        return;
    else
    {

        D2Act5Quest2Strc* pQuestDataEx = &pQuestData->tAct5Quest2;
        const int nIndex = sub_000000014054A6A0(pQuestData, pTarget);
        if (nIndex < 0 || pQuestDataEx->bCageOpened[nIndex] == 1)
            return;
    
        D2CoordStrc tCoords;
        tCoords.nX = pQuestDataEx->pCagePosition[nIndex].nX + 12;
        tCoords.nY = pQuestDataEx->pCagePosition[nIndex].nY;
        D2ActiveRoomStrc* pTargetRoom = UNITS_GetRoom(pTarget);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        bool bFound = false;
        if (!pRoom)
            return;
    
        D2ActiveRoomStrc** ppRooms;
        int nRooms;
        DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRooms, &nRooms);
        for (unsigned int i = 0; i < (unsigned int)nRooms; ++i)
        {
            D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(ppRooms[i]);
            while (pUnit)
            {
                if (UNITS_GetUnitType(pUnit) == 1 && UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__) == 434 && UNITS_GetUnitMode(pUnit) == 12 && UNITS_GetDistanceToOtherUnit(pUnit, pTarget) < 15)
                {
                    pTargetRoom = UNITS_GetRoom(pUnit);
                    UNITS_GetCoords(pUnit, &tCoords);
                    tCoords.nX += 2;
                    bFound = true;
                    break;
                }
                pUnit = ArgSame(sub_000000014034B4A0_GetRoomNext(pUnit));
            }
        }
    
        if (!bFound)
            return;
    
        const int nY = tCoords.nY;
        const int nX = tCoords.nX;
        pQuestDataEx->bCageOpened[nIndex] = 1;
        pRoom = COLLISION_GetRoomBySubTileCoordinates(pTargetRoom, nX, nY);
        D2UnitStrc* pPortal = sub_000000014032B170(2, 189, tCoords.nX, tCoords.nY, pQuestData->pGame, pRoom, 1, 1, 0, nullptr);
        if (!pPortal)
        {
            pPortal = sub_000000014032B170(2, 189, tCoords.nX - 2, tCoords.nY, pQuestData->pGame, pRoom, 1, 1, 0, nullptr);
            if (!pPortal && pRoom)
            {
                D2ActiveRoomStrc* pFreeRoom;
                pFreeRoom = pRoom;
                QUESTS_GetFreePosition(nullptr, pRoom, &tCoords, 2, 0x8000, &pFreeRoom);
                if (pFreeRoom)
                    pPortal = sub_000000014032B170(2, 189, tCoords.nX, tCoords.nY, pQuestData->pGame, pFreeRoom, 1, 1, 0, nullptr);
                else
                    pPortal = sub_000000014032B170(2, 189, tCoords.nX, tCoords.nY, pQuestData->pGame, pRoom, 1, 1, 0, nullptr);
            }
        }
    
        if (pPortal)
        {
            pQuestDataEx->bPortalSpawned[nIndex] = 1;
            pQuestDataEx->nPortalGUIDs[nIndex] = UNITS_GetUnitId(pPortal, __FILE__, __LINE__);
            EVENT_SetEvent(pQuestData->pGame, pPortal, 7, pQuestData->pGame->dwGameFrame + 25, 0, 0, 0);
            DUNGEON_ToggleHasPortalFlag(UNITS_GetRoom(pPortal), 0);
        }
    
        D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame,pPlayer);
        if (pQuestDataEx->nBarbsInWaves == pQuestDataEx->nKilledWussies + pQuestDataEx->nFreedWussies && pQuestDataEx->abWaveRescued[0] && pQuestDataEx->abWaveRescued[1] && pQuestDataEx->abWaveRescued[2])
        {
            if (pQuestDataEx->nFreedWussies > 11)
            {
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 3, nullptr, StatusCallback, true);
                if (!GetState<36,0>(pQuestFlags) && !GetState<36,1>(pQuestFlags))
                {
                    SetState<36,13>(pQuestFlags);
                    SetState<36,1>(pQuestFlags);
                    const int nFreed = pQuestDataEx->nFreedWussies;
                    if (nFreed == 15)
                        SetState<36,5>(pQuestFlags);
                    else if (nFreed == 14)
                        SetState<36,6>(pQuestFlags);
                    else
                        SetState<36,7>(pQuestFlags);
                }
    
                SUNIT_IterateUnitsOfType(pGame, 0, pPlayer, PrimaryCallback);
                SUNIT_IterateUnitsOfType(pGame, 0, pPlayer, CompletionCallback);
                SUNIT_IterateUnitsOfType(pGame, 0, pPlayer, SoundCallback);
            }
            else
            {
                SUNIT_IterateUnitsOfType(pGame, 0, pPlayer, CompletionCallback);
            }
        }
        else
        {
            SetState<36,4>(pQuestFlags);
            if (pQuestDataEx->nKilledWussies < 5)
            {
                pQuestData->nStatusFlags = 32;
                QUESTS_UnitIterate(pQuestData, 2, nullptr, StatusCallback, true);
            }
    
            pQuestDataEx->bQualKehkActivated = 0;
        }
    }
}
