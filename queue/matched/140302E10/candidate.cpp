#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;
struct D2GameStrc;

// A 5-byte packet: its id, then the townsperson's unit id.
#pragma pack(push, 1)
struct Packet_140302E10
{
    unsigned char nId;                      // 0x00
    int nUnitId;                            // 0x01
};
#pragma pack(pop)

struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int aStates[1];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    char unk0x010[0x88 - 0x10];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x124 - 0x90];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                  // 0x128
    char unk0x12C[0x1BD - 0x12C];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

struct D2DrlgLevelStrc { char unk0x000[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char unk0x00[0x90]; D2DrlgLevelStrc* pLevel; };
struct D2ActiveRoomStrc { char unk0x00[0x18]; D2DrlgRoomStrc* data; };

struct D2QuestDataStrc;
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x0107[0x21D8 - 0x107];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    int nEventType;                             // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    void* unk0x20;                          // 0x20
    unsigned long long nNPCNo;              // 0x28
    unsigned short nMessageIndex;           // 0x30
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char unk0x004[0xC];
    unsigned char nAct;                   // 0x010
    char unk0x011[0x270 - 0x11];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x270
    char unk0x2F0[0x20];
    D2QuestDataStrc* next;                  // 0x310
};

struct D2DataTablesStrc
{
    char unk0x0000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
void sub_0000000140329E80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPlayer, unsigned char nMode);   // 0x0000000140329E80
// iblis: differs the same object, seen through the types this unit names
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline bool UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || (pUnit->dwFlagEx & 0x10000))
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList || pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStates[nState >> 5] & (1u << (nState & 31));
}

// States belong to players, monsters and missiles only.
inline int UNITS_HasState(D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    return STATES_CheckState(pUnit, nState);
}

inline void QUESTS_CallEvent(D2QuestArgStrc& tArg)
{
    D2QuestInfoStrc* pQuestControl = tArg.pGame->pQuestControl;
    if (!pQuestControl)
        return;
    D2QuestDataStrc* pQuestLocal = pQuestControl->pLastQuest;
    D2QuestDataStrc*& pQuest = pQuestLocal;
    unsigned char nAct = 0xFF;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(tArg.pPlayer);
    if (pRoom)
        nAct = DATATBLS_GetActFromLevel(tArg.pGame->nItemsTxtVersion, pRoom->data->pLevel->nLevelId);
    for (; pQuest; pQuest = pQuest->next)
    {
        void (*pfCallback)(D2QuestDataStrc*, D2QuestArgStrc*) = pQuest->pfCallback[tArg.nEventType];
        if (pfCallback && (nAct == 0xFF || nAct == pQuest->nAct))
            pfCallback(pQuest, &tArg);
    }
}

inline void QUESTS_NpcDeactivate(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc)
{
    D2QuestArgStrc tArg;
    tArg.pGame = pGame;
    tArg.pTarget = pNpc;
    tArg.pPlayer = pPlayer;
    tArg.nEventType = 2;
    QUESTS_CallEvent(tArg);
}

// Handles the packet that ends a talk: the townsperson turns away, and the quests hear of it.
// 0x0000000140302E10
int sub_0000000140302E10(D2GameStrc* pGame, D2UnitStrc* pPlayer, const void* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_140302E10));
    Packet_140302E10 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    if (UNITS_IsDead(pPlayer) || UNITS_HasState(pPlayer, 54))
        return 1;
    D2UnitStrc* pNpc = sub_0000000140377F60(pPlayer, tPacket.nUnitId);
    sub_0000000140329E80(pGame, pNpc, pPlayer, 0);
    if (pNpc)
        QUESTS_NpcDeactivate(pGame, pPlayer, pNpc);
    return 0;
}
