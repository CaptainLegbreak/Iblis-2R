#include "D2Assert.h"
#include <string.h>
// Actual verified hash-bucket helper; internal noinline linkage exposes preserved registers. Compared independently if target matches.

// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
    D2UnitStrc* pSpecialList;         // 0x3630, proved by current caller
};

__declspec(noinline)
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

struct D2AiControlStrc;
struct D2MonsterData_339 {char pad0[0x30];D2AiControlStrc*pAiControl;};
struct D2UnitStrc{int dwUnitType;unsigned int dwClassId;int dwUnitId,mode;D2MonsterData_339*pMonsterData;char pad18[0x140];D2UnitStrc*nextBucket;};
struct D2MinionList_339{int dwMinionGUID;D2MinionList_339*pNext;};
struct D2AiControlStrc{char pad0[0x38];unsigned short nAiFlags;char pad3A[0xa];int dwAiParam[3];char pad50[0x10];D2GameStrc*pGame;int dwOwnerGUIDEx,dwOwnerTypeEx;D2MinionList_339*pMinionList;};
// Uses the actual generic helper above, preserving its proven R8 GUID value across the call.
inline D2UnitStrc* Resolve_339(D2GameStrc* game,int type,int id){D2_ASSERT(game);D2UnitStrc** list;if(type==5)list=&game->pSpecialList;else list=sub_000000014032BC10(type,game,static_cast<unsigned>(id));if(list){for(auto unit=*list;unit;unit=unit->nextBucket)if(unit->dwUnitId==id)return unit;}return nullptr;}

struct HeapInit_14075F1C0;
HeapInit_14075F1C0*sub_000000014075F1C0(); // 0x000000014075F1C0
// iblis: differs actual initializer return is unused; legacy callers declared void.
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct Allocator_339{virtual void Slot0();virtual void*Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
inline int UnitType_339(D2UnitStrc*u){return u?u->dwUnitType:6;}
// Actual Codex AiGeneral.cpp GetAiControl source; physical D2R field offsets are observed.
inline D2AiControlStrc*Control_339(D2UnitStrc*u){if(!u||u->dwUnitType!=1)return nullptr;if(!u->pMonsterData)return nullptr;return u->pMonsterData->pAiControl;}
// D2R adds clearing low owner flags when detaching; other owner-field writes follow actual Codex/D2MOO behavior.
inline void Free_339(D2MinionList_339*node){sub_000000014075F1C0();reinterpret_cast<Allocator_339*>((char*)&allocator)->Free(node);}
inline int UnitId(D2UnitStrc* pUnit) { int nId = -1; if (pUnit) nId = pUnit->dwUnitId; return nId; }
// Makes a monster the leader of its group.
inline void SetLeader(D2UnitStrc* pUnit, int nGuid, D2GameStrc* pGame)
{
    if (UnitType_339(pUnit) == 1)
    {
        D2AiControlStrc* const pControl = Control_339(pUnit);
        pControl->nAiFlags |= 3;
        pControl->dwOwnerGUIDEx = nGuid;
        pControl->dwOwnerTypeEx = 1;
        pControl->pGame = pGame;
    }
}
// Puts a monster under a leader.
inline void SetOwner(D2UnitStrc* pUnit, int nGuid, D2GameStrc* pGame)
{
    if (UnitType_339(pUnit) == 1)
    {
        D2AiControlStrc* const pControl = Control_339(pUnit);
        pControl->nAiFlags &= 0xFFFC;
        pControl->dwOwnerGUIDEx = nGuid;
        pControl->dwOwnerTypeEx = 1;
        pControl->pGame = pGame;
    }
}
inline void AddMinion(D2UnitStrc* pLeader, D2UnitStrc* pMinion)
{
    if (UnitType_339(pLeader) == 1)
    {
        D2AiControlStrc* const pControl = Control_339(pLeader);
        sub_000000014075F1C0();
        D2MinionList_339* const pNode = (D2MinionList_339*)reinterpret_cast<Allocator_339*>((char*)&allocator)->Alloc(sizeof(D2MinionList_339), 16);
        memset(pNode, 0, sizeof(D2MinionList_339));
        pNode->dwMinionGUID = UnitId(pMinion);
        if (pControl->pMinionList)
            pNode->pNext = pControl->pMinionList;
        pControl->pMinionList = pNode;
    }
}

// Hands a group to the first of its minions that still lives: it becomes the leader of the old one and of the rest.
// 0x00000001402EF640
void sub_00000001402EF640(D2UnitStrc* pUnit, D2AiControlStrc* pAiControl)
{
    D2MinionList_339* pNode = pAiControl->pMinionList;
    if (!pNode)
        return;
    for (D2MinionList_339* p = pNode; p; p = p->pNext)
    {
        D2GameStrc* const pG = pAiControl->pGame;
        D2_ASSERT(pG);
        const int nGuid = p->dwMinionGUID;
        D2UnitStrc* const pLeader = Resolve_339(pG, 1, nGuid);
        if (pLeader)
        {
            D2GameStrc* const pGame = pAiControl->pGame;
            pAiControl->pMinionList = nullptr;
            SetLeader(pLeader, nGuid, pGame);
            SetOwner(pUnit, nGuid, pGame);
            AddMinion(pLeader, pUnit);
            while (pNode)
            {
                D2MinionList_339* const pNext = pNode->pNext;
                D2UnitStrc* const pMinion = Resolve_339(pGame, 1, pNode->dwMinionGUID);
                if (pMinion && pMinion != pLeader)
                {
                    SetOwner(pMinion, nGuid, pGame);
                    AddMinion(pLeader, pMinion);
                }
                Free_339(pNode);
                pNode = pNext;
            }
            return;
        }
    }
}
