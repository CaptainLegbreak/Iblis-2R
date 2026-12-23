// After Iblis-Codex's SUNITINACTIVE_CompressInactiveMonster (1.14d, Source/D2Game/UNIT/SUnitInactive.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned __int64 nSize);
extern "C" void* memset(void* pDst, int nValue, unsigned __int64 nSize);
#pragma function(memcpy)

struct D2PathNodesStrc;
struct D2MinionListStrc;
struct D2AiControlStrc
{
    int nSpecialState;                      // 0x00
    char unk0x04[0x34];
    unsigned short nAiFlags;                // 0x38
    char unk0x3A[0x2E];
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
    D2MinionListStrc* pMinionList;          // 0x70
};
struct D2MonsterAiStateStrc
{
    char aData[0x38];
};
struct D2SavedNameStrc
{
    char aName[0x10];
    void CopyTo(char* pDst) const { memcpy(pDst, aName, sizeof(aName)); }
};
struct D2MonsterDataStrc
{
    char unk0x00[0x08];
    D2SavedNameStrc tSavedName;             // 0x08
    unsigned short wNameSeed;               // 0x18
    unsigned short nTypeFlag;               // 0x1A
    char unk0x1C[0x04];
    unsigned char nMonUmods[10];            // 0x20
    unsigned short wBossHcIdx;              // 0x2A
    char unk0x2C[0x04];
    unsigned char nSummonerFlags;           // 0x30
    char unk0x31[0x07];
    D2AiControlStrc* pAiControl;            // 0x38
    char unk0x40[0x34];
    int nLevelId;                           // 0x74
    D2MonsterAiStateStrc tSavedState;       // 0x78
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2QuestDataStrc
{
    char unk0x00[0x12];
    unsigned char bActive;                  // 0x12
    char unk0x13[0x0E];
    unsigned char bWaitingForBoss;          // 0x21
    unsigned char bBossAssigned;            // 0x22
    char unk0x23;
    int nBossGUID;                          // 0x24
    char unk0x28[0x2C8];
    int eFilter;                            // 0x2F0
};
struct D2QuestChainStrc
{
    D2QuestDataStrc* pQuestData;            // 0x00
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x37];
    UnitEvent* next;                        // 0x38
};
struct StatList;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char unk0x40[0x48];
    StatList* pStatListEx;                  // 0x88
    char unk0x90[0x30];
    D2QuestChainStrc* pQuestEventList;      // 0xC0
    char unk0xC8[0x5C];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
    char unk0x12C[0x1C];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2LevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
    char unk0x20[0x60];
    D2DrlgCoordsStrc tCoords;               // 0x80
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
// A monster put to sleep with its room.
struct D2InactiveMonsterNodeStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nClassId;                           // 0x08
    int nUnitId;                            // 0x0C
    unsigned int nUnitFlags;                // 0x10
    unsigned int nUnitFlagsEx;              // 0x14
    unsigned int nTypeFlags;                // 0x18
    int nOwnerId;                           // 0x1C
    D2MinionListStrc* pMinionList;          // 0x20
    D2PathNodesStrc* pMapAI;                // 0x28
    int nAiSpecialState;                    // 0x30
    int nLevelId;                           // 0x34
    unsigned short nNameSeed;               // 0x38
    unsigned char nMonUMods[9];             // 0x3A
    char unk0x43;
    short nBossHcIdx;                       // 0x44
    char unk0x46[0x02];
    int nExperience;                        // 0x48
    int nMaxHitpoints;                      // 0x4C
    int nHitpoints;                         // 0x50
    int nCmdParam1;                         // 0x54
    int nCmdParam2;                         // 0x58
    int nGameFrame;                         // 0x5C
    D2MonsterAiStateStrc tSavedState;       // 0x60
    char aSavedName[0x10];                  // 0x98
    int nStat16F;                           // 0xA8
    char unk0xAC[0x04];
    D2InactiveMonsterNodeStrc* pNext;       // 0xB0
};
struct Node
{
    int key, id;
    void* first;
    D2InactiveMonsterNodeStrc* second;
    void* third;
    Node* next;
};
struct Object;
template <class T>
struct Array_14037CA10
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    const T* begin() const { return pData; }
    const T* end() const { return pData + nSize; }
};
struct D2DataTablesStrc
{
    char unk0x0[0x470];
    Array_14037CA10<short> tCurseStates;    // 0x470
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct Entry_140254A60
{
    char unk0x00[0x1C];
    int state;                              // 0x1C
};
struct List;
struct Unit_140254A60;
struct StatRecord;
struct HeapInit_1407D0100;
struct Heap;
struct Vtable
{
    void* slot0;
    void* (*Allocate)(Heap*, unsigned, unsigned);
};
struct Heap
{
    Vtable* vtable;
};
extern Heap g_0000000141D0B100;   // 0x0000000141D0B100
// iblis: differs actual allocator virtualslot8 view.

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
Entry_140254A60* sub_0000000140254A60(Unit_140254A60* pUnit, int nState);   // 0x0000000140254A60
void sub_0000000140252850(unsigned char nVersion, void* pList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
void SUNITINACTIVE_SaveSpecialMonsterParameters(D2GameStrc* pGame, D2UnitStrc* pUnit, D2InactiveMonsterNodeStrc* pNode);   // 0x000000014037C830
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
Node* sub_000000014037C520(D2GameStrc* pGame, int nAct, int nX, int nY, int bCreate);   // 0x000000014037C520

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}
inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->next;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
inline void MONSTERS_CopySavedState(D2UnitStrc* pUnit, D2MonsterAiStateStrc* pState)
{
    D2MonsterDataStrc* pMonsterData = (pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : 0;
    if (pMonsterData)
        *pState = pMonsterData->tSavedState;
}
inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}
inline unsigned short MONSTERUNIQUE_GetNameSeed(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->wNameSeed;
    return 0;
}
inline int MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, int nFlag)
{
    const unsigned short wMask = (unsigned short)nFlag;
    D2MonsterDataStrc* pData = (pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : 0;
    if (!pData)
        return 0;
    return (unsigned short)(pData->nTypeFlag & wMask) != 0;
}
inline short MONSTERUNIQUE_GetBossHcIdx(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = (pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : 0;
    if (!pMonsterData)
        return -1;
    return pMonsterData->wBossHcIdx;
}
inline int MONSTER_CheckSummonerFlag(D2UnitStrc* pUnit, int nFlagArg)
{
    const unsigned short nFlag = (unsigned short)nFlagArg;
    D2MonsterDataStrc* pMonsterData = (pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : 0;
    if (!pMonsterData)
        return 0;
    return (unsigned short)(pMonsterData->nSummonerFlags & nFlag) != 0;
}
inline int MONSTER_GetLevelId(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = (pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : 0;
    if (!pData)
        return 0;
    return pData->nLevelId;
}
inline unsigned char* MONSTERUNIQUE_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = (pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : 0;
    if (!pMonsterData)
        return 0;
    return pMonsterData->nMonUmods;
}
__forceinline D2AiControlStrc* AIGENERAL_GetAiControlFromUnitByType(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = (pUnit && pUnit->dwUnitType == 1) ? pUnit->pMonsterData : 0;
    if (!pMonsterData)
        return 0;
    return pMonsterData->pAiControl;
}
inline int AIUTIL_CheckAiControlFlag(D2AiControlStrc* pAiControl, unsigned short nFlag)
{
    if (pAiControl->nAiFlags & nFlag)
        return 1;
    return 0;
}
inline void AIGENERAL_GetAiControlInfo(D2UnitStrc* pUnit, int* pOwnerGUID, int* pOwnerType, int* pAiControlFlag1, int* pAiControlFlag2, D2MinionListStrc** ppMinionList)
{
    const int nType = pUnit ? pUnit->dwUnitType : -1;
    if (nType != 1)
    {
        *pOwnerGUID = -1;
        return;
    }

    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnitByType(pUnit);
    if (pAiControl->dwOwnerTypeEx != 1)
    {
        *pOwnerGUID = -1;
        return;
    }

    *pOwnerGUID = pAiControl->dwOwnerGUIDEx;
    *pOwnerType = pAiControl->dwOwnerTypeEx;
    *pAiControlFlag1 = AIUTIL_CheckAiControlFlag(pAiControl, 1);
    *pAiControlFlag2 = AIUTIL_CheckAiControlFlag(pAiControl, 2);
    *ppMinionList = pAiControl->pMinionList;
    pAiControl->dwOwnerGUIDEx = -1;
    pAiControl->pMinionList = 0;
}
inline D2SavedNameStrc* MONSTERS_GetSavedName(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return &pUnit->pMonsterData->tSavedName;
    return nullptr;
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}
inline int UnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatList* pStats = pUnit->pStatListEx;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, pRecord);
}
inline void QUESTS_SetGoldenBirdSpawn(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestChainStrc* pQuestChain = pUnit->pQuestEventList;
    if (!pQuestChain)
        return;
    if (DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit))) != 2)
        return;
    D2QuestDataStrc* pQuestData = pQuestChain->pQuestData;
    if (pQuestData->eFilter != 20 || pQuestData->bActive != 1)
        return;
    if (pQuestData->bBossAssigned != 1)
        return;
    if (pQuestData->nBossGUID == pUnit->dwUnitId)
    {
        pQuestData->bBossAssigned = 0;
        pQuestData->bWaitingForBoss = 1;
    }
}

// Puts a monster to sleep with its room: notes what it has to get back when it wakes up, and files it by the room.
// 0x000000014037CA10
void SUNITINACTIVE_CompressInactiveMonster(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pUnit || !pRoom)
        return;

    const D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nItemsTxtVersion);
    for (const int nState : pDataTables->tCurseStates)
    {
        if (sub_000000014029D380(pUnit, nState))
        {
            Entry_140254A60* pStatList = sub_0000000140254A60((Unit_140254A60*)pUnit, nState);
            if (pStatList)
            {
                sub_0000000140252850(GetVersion(pUnit), pStatList);
                if (pStatList->state >= 0)
                    STATLIST_FreeStatList(pGame->nItemsTxtVersion, (List*)pStatList);
            }
        }
    }

    EVENT_DeleteEvent(pGame, pUnit, 2);

    sub_00000001407D0100();
    D2InactiveMonsterNodeStrc* pNode = (D2InactiveMonsterNodeStrc*)g_0000000141D0B100.vtable->Allocate(&g_0000000141D0B100, sizeof(D2InactiveMonsterNodeStrc), 16);
    memset(pNode, 0, sizeof(D2InactiveMonsterNodeStrc));

    pNode->nOwnerId = -1;
    pNode->nX = CLIENTS_GetUnitX(pUnit);
    pNode->nY = CLIENTS_GetUnitY(pUnit);
    pNode->nClassId = pUnit->dwClassId;
    pNode->nGameFrame = pGame->dwGameFrame;
    pNode->nAiSpecialState = AIGENERAL_GetAiControl(pUnit)->nSpecialState;
    pNode->nNameSeed = MONSTERUNIQUE_GetNameSeed(pUnit);
    SUNITINACTIVE_SaveSpecialMonsterParameters(pGame, pUnit, pNode);

    if (MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 4))
        pNode->nTypeFlags |= 2;

    if (MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 2))
    {
        pNode->nTypeFlags |= 0x800;
        pNode->nBossHcIdx = MONSTERUNIQUE_GetBossHcIdx(pUnit);
    }

    if (MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 1))
    {
        pNode->nTypeFlags |= 1;
        QUESTS_SetGoldenBirdSpawn(pGame, pUnit);
    }

    if (MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 0x10))
        pNode->nTypeFlags |= 0x20;

    if (MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 0x200))
        pNode->nTypeFlags |= 0x1000;

    if (MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 0x400))
        pNode->nTypeFlags |= 0x2000;

    if (MONSTER_CheckSummonerFlag(pUnit, 2))
        pNode->nTypeFlags |= 0x40;

    const int nAlignment = STATLIST_GetUnitAlignment(pUnit);
    if (nAlignment == 2)
        pNode->nTypeFlags |= 0x100;
    else if (nAlignment == 0)
        pNode->nTypeFlags |= 0x200;
    else if (nAlignment == 1)
        pNode->nTypeFlags |= 0x80;

    pNode->nExperience = UnitStat(pUnit, 13, 0);
    pNode->nMaxHitpoints = UnitStat(pUnit, 7, 0);
    pNode->nHitpoints = UnitStat(pUnit, 6, 0);
    pNode->nLevelId = MONSTER_GetLevelId(pUnit);

    const unsigned char* pMonUMods = MONSTERUNIQUE_GetUMods(pUnit);
    if (pMonUMods)
    {
        for (int i = 0; i < 9; ++i)
            pNode->nMonUMods[i] = pMonUMods[i];
    }

    if (pUnit->dwAnimMode == 12 || pUnit->dwAnimMode == 0)
        pNode->nTypeFlags |= 4;

    D2MinionListStrc* pMinionList;
    int nOwnerGUID;
    int nOwnerType;
    int nFlag1;
    int nFlag2;
    AIGENERAL_GetAiControlInfo(pUnit, &nOwnerGUID, &nOwnerType, &nFlag1, &nFlag2, &pMinionList);

    if (nOwnerGUID != -1 && nOwnerType == 1)
    {
        pNode->nOwnerId = nOwnerGUID;
        pNode->pMinionList = pMinionList;
        if (nFlag1)
            pNode->nTypeFlags |= 8;
        if (nFlag2)
            pNode->nTypeFlags |= 0x10;
    }

    pNode->nUnitId = pUnit->dwUnitId;
    pNode->nUnitFlags = pUnit->dwFlags;
    pNode->nUnitFlagsEx = pUnit->dwFlagEx;

    MONSTERS_CopySavedState(pUnit, &pNode->tSavedState);

    const D2SavedNameStrc* pSavedName = MONSTERS_GetSavedName(pUnit);
    if (pSavedName)
        pSavedName->CopyTo(pNode->aSavedName);

    pNode->nStat16F = UnitStat(pUnit, 0x16F, 0);

    const D2DrlgCoordsStrc tCoords = pRoom->tCoords;
    const unsigned char nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, pRoom->pDrlgRoom->pLevel->nLevelId);
    Node* pList = sub_000000014037C520(pGame, nAct, tCoords.nSubtileX, tCoords.nSubtileY, 1);
    pNode->pNext = pList->second;
    pList->second = pNode;
}
