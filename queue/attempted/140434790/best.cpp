#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct UnitHolder;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
};
struct D2GameStrc
{
    char p000[0x104];
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int dwGameFrame;                        // 0x170
    char p174[0x2064];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
    int dwInteractId;                       // 0x0F8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x33];
    D2CoordStrc tPlace1;                    // 0x050
    D2CoordStrc tPlace2;                    // 0x058
    D2CoordStrc tPlace3;                    // 0x060
    char p068[0x180];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* pNext;                 // 0x310
};

void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
};
struct D2StaticPathStrc
{
    char p000[0x10];
    union { D2CoordStrc tCoord; struct { int nX; int nY; }; };// 0x010
};
struct D2DataTablesStrc
{
    char p000[0x1118];
    unsigned short nClassId1;               // 0x1118
    unsigned short nClassId2;               // 0x111A
    unsigned short nClassId3;               // 0x111C
};
struct D2DataTableEntry
{
    D2DataTablesStrc* pTables;              // 0x00
    void* p08;                              // 0x08
};
extern D2DataTableEntry g_aDataTables[4];   // 0x0000000141E14C40
D2UnitStrc* sub_000000014036C0C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2CoordStrc* pCoord, int nUnused, int nClassId);   // 0x000000014036C0C0

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(nQuestId >= 0);
    if (!pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->pNext)
    {
        if (pQuestData->id == nQuestId)
            return pQuestData;
    }
    return nullptr;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (D2DynamicPathStrc* pPath = pUnit->pDynamicPath)
        {
            pCoord->nX = pPath->wPosX;
            pCoord->nY = pPath->wPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}



// Drops the item of one of three marked places when the object there is used.
// 0x0000000140434790
void sub_0000000140434790(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2CoordStrc tCoord;
    UNITS_GetCoords(pUnit, &tCoord);
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 23);
    if (!pQuestData)
        return;
    // the fourth argument is never read and the link removed it, so its value here is not known
    if (tCoord.nX == pQuestData->tPlace1.nX && tCoord.nY == pQuestData->tPlace1.nY)
    {
        // the fourth argument is never read and the link removed it, so its value here is not known
        if (!sub_000000014036C0C0(pGame, pUnit, &pQuestData->tPlace1, 0, GetTables(pGame->nItemsTxtVersion)->nClassId1))
            Event(pGame, pUnit, 7, pGame->dwGameFrame + 10, nullptr, 0, 0, 0);
    }
    else if (tCoord.nX == pQuestData->tPlace2.nX && tCoord.nY == pQuestData->tPlace2.nY)
    {
        // the fourth argument is never read and the link removed it, so its value here is not known
        if (!sub_000000014036C0C0(pGame, pUnit, &pQuestData->tPlace2, 0, GetTables(pGame->nItemsTxtVersion)->nClassId2))
            Event(pGame, pUnit, 7, pGame->dwGameFrame + 10, nullptr, 0, 0, 0);
    }
    else if (tCoord.nX == pQuestData->tPlace3.nX && tCoord.nY == pQuestData->tPlace3.nY)
    {
        // the fourth argument is never read and the link removed it, so its value here is not known
        if (!sub_000000014036C0C0(pGame, pUnit, &pQuestData->tPlace3, 0, GetTables(pGame->nItemsTxtVersion)->nClassId3))
            Event(pGame, pUnit, 7, pGame->dwGameFrame + 10, nullptr, 0, 0, 0);
    }
}
