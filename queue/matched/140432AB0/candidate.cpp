#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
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
    int frame;                              // 0x170
    char p174[0x2064];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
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
    char p0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x95];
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
    char p01D[0x1CB];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* pNext;                 // 0x310
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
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
    D2CoordStrc tCoord;                     // 0x010
};
struct D2TxtRecord_000000014029C050
{
    char p000[0x9C];
    unsigned int dwFrameCnt1;               // 0x09C
};
struct D2Act4Quest2Strc
{
    char p000[0x54];
    bool bSpawnPortalToAct5Pending;         // 0x054
    bool bPortalToAct5Spawned;              // 0x055
};
void sub_000000014036AF70(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom);   // 0x000000014036AF70
D2UnitStrc* AllocUnit(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nArg7, int nMode, int nArg9, void* pArg10);   // 0x00000001403767C0
// iblis: differs the same object, seen through the types this unit names
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nClassId);   // 0x000000014029C050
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
            pCoord->nY = pPath->wPosY;
            pCoord->nX = pPath->wPosX;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}



// ACT4Q2_SpawnPortalToHarrogath (1.14d, body from Iblis-Codex): opens the portal to act 5 next to the target.
// 0x0000000140432AB0
void sub_0000000140432AB0(D2CoordStrc tCoord, D2Act4Quest2Strc* pQuestDataEx, D2QuestArgStrc* pQuestArg)
{
    UNITS_GetCoords(pQuestArg->pTarget, &tCoord);
    tCoord.nX += 5;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pQuestArg->pTarget);
    D2ActiveRoomStrc* pNearRoom = UNITS_GetRoom(pQuestArg->pTarget);
    D2_ASSERT(pQuestArg->pTarget);
    // the first argument is never read and the link removed it, so its value here is not known
    sub_000000014036AF70(nullptr, pNearRoom, &tCoord, 2, 0x400, &pRoom);
    if (!pRoom)
        return;
    D2UnitStrc* pPortal = AllocUnit(2, 566, tCoord.nX, tCoord.nY, pQuestArg->pGame, pRoom, 1, 1, 0, nullptr);
    D2TxtRecord_000000014029C050* pObjectsTxt = sub_000000014029C050(pQuestArg->pGame->nItemsTxtVersion, 566);
    Event(pQuestArg->pGame, pPortal, 1, pQuestArg->pGame->frame + (pObjectsTxt->dwFrameCnt1 >> 7), nullptr, 0, 0, 0);
    if (pPortal)
    {
        pQuestDataEx->bSpawnPortalToAct5Pending = false;
        pQuestDataEx->bPortalToAct5Spawned = true;
        pPortal->dwFlagEx |= 0x3000000;
    }
}
