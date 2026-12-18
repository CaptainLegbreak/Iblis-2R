// 0x0000000140555270  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's SKILLS_SrvSt14_Hydra (1.14d 0x005C9220, Source/D2Game/SKILLS/SkillSor.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2AnimDataRecordStrc;
struct D2AnimSeqTxt;
struct D2ArenaStrc;
struct D2ClientInfoStrc;
struct D2ClientStrc;
struct D2CltUnitEventStrc;
struct D2CombatStrc;
struct D2CriticalSectionStrc;
struct D2DrlgActStrc;
struct D2DrlgCoordsStrc;
struct D2DrlgDeleteStrc;
struct D2DrlgRoomStrc;
struct D2DrlgRoomTilesStrc;
struct D2DynamicPathStrc;
struct D2EventTimerQueueStrc;
struct D2EventTimerStrc;
struct D2GameLinkStrc;
struct D2GameStrc;
struct D2GfxLightStrc;
struct D2HoverTextStrc;
struct D2InactiveUnitListStrc;
struct D2InventoryStrc;
struct D2ItemDataStrc;
struct D2MissileDataStrc;
struct D2MonsterDataStrc;
struct D2MonsterRegionStrc;
struct D2NpcControlStrc;
struct D2ObjectControlStrc;
struct D2ObjectDataStrc;
struct D2PacketListStrc;
struct D2PartyControlStrc;
struct D2PlayerDataStrc;
struct D2QuestChainStrc;
struct D2QuestInfoStrc;
struct D2RoomCollisionGridStrc;
union D2SeedStrc;
struct D2SkillListStrc;
struct D2StatListExStrc;
struct D2StaticPathStrc;
struct D2TargetNodeStrc;
struct D2TimerArgStrc;
struct D2UnitEventStrc;
struct D2UnitGfxDataStrc;
struct D2UnitPacketListStrc;
struct D2UnitStrc;

union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned __int64 lSeed;
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;
    int nSubtileY;
    int nSubtileWidth;
    int nSubtileHeight;
    int nTileXPos;
    int nTileYPos;
    int nTileWidth;
    int nTileHeight;
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;
    unsigned int nMaxClients;
    D2DrlgRoomTilesStrc* pRoomTiles;
    int nTileCount;
    D2DrlgRoomStrc* pDrlgRoom;
    unsigned char nCurrentDeathIndex;
    unsigned char pad0x15[3];
    D2DrlgDeleteStrc* pDrlgDelete;
    D2UnitStrc* pUnitUpdate;
    D2RoomCollisionGridStrc* pCollisionGrid;
    int nNumRooms;
    int nAllies;
    D2DrlgActStrc* pAct;
    int unused0x30;
    unsigned int dwFlags;
    int nLastDeadGUIDs[4];
    D2ClientStrc** ppClients;
    D2DrlgCoordsStrc tCoords;
    D2SeedStrc pSeed;
    D2UnitStrc* pUnitFirst;
    unsigned int nNumClients;
    D2ActiveRoomStrc* pRoomNext;
};
struct D2GameLinkStrc
{
    D2GameLinkStrc* pPrevLink;
    D2GameStrc* pNext;
};
struct D2GameStrc
{
    unsigned int dwHashValue;
    D2GameLinkStrc tLinkToSlot;
    D2GameLinkStrc tLinkToFull;
    unsigned char unused0x14[4];
    D2CriticalSectionStrc* lpCriticalSection;
    D2ClientInfoStrc* pClientInfo;
    int unused0x24;
    unsigned short nGameId;
    char szGameName[16];
    char szGamePassword[16];
    char szGameDesc[32];
    unsigned char nGameType;
    unsigned char nArenaTemplate;
    unsigned char nMaxLevelDifference;
    unsigned char nDifficulty;
    unsigned char nMaxPlayers;
    unsigned char pad0x6F;
    int bExpansion;
    int dwGameType;
    unsigned short wItemFormat;
    unsigned char pad0x7A[2];
    unsigned int dwInitSeed;
    int dwObjSeed;
    int InitSeed;
    D2ClientStrc* pClientList;
    int nClients;
    int dwLastUsedUnitGUID[6];
    int dwGameFrame;
    unsigned int nFrameRate;
    unsigned int nFramesSinceLastFrameRateUpdate;
    unsigned int nPreviousUpdateTickCount;
    D2EventTimerQueueStrc* pTimerQueue;
    D2DrlgActStrc* pAct[5];
    D2SeedStrc pGameSeed;
    D2InactiveUnitListStrc* pInactiveUnitList[5];
    unsigned int dwMonSeed;
    D2MonsterRegionStrc* pMonReg[1024];
    D2ObjectControlStrc* pObjectControl;
    D2QuestInfoStrc* pQuestControl;
    D2TargetNodeStrc* pTargetNodes[10];
    D2UnitStrc* pUnitList[5][128];
    D2UnitStrc* pTileList;
    unsigned int dwUniqueFlags[128];
    D2NpcControlStrc* pNpcControl;
    D2ArenaStrc* pArenaCtrl;
    D2PartyControlStrc* hParty;
    unsigned char nBossFlagList[64];
    int dwPathTypesCount[17];
    int nTotalPathTypesCount;
    unsigned int nLastUpdateSystemTimeMs;
    unsigned int nCreationTimeMs_Or_CPUTargetRatioFP10;
    int nTickCountSinceNoClients;
    unsigned int nSyncTimer;
    int nDebugBreakTrigger;
    unsigned char unused0x1DCC[8];
    union
    {
        int nUberFields[8];
        struct
        {
            int unused0x1DD4[4];
            unsigned int dwUberSandsCounter;
            int bUberBaalKilled;
            int bUberDiabloKilled;
            int bUberMephistoKilled;
        };
    };

    void OBJRGN_BroadcastServerText(const char* szText);
};
struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    unsigned int dwUnitId;
    union
    {
        int dwAnimMode;
        int dwItemMode;
        int dwMissileMode;
    };
    union
    {
        D2PlayerDataStrc* pPlayerData;
        D2ItemDataStrc* pItemData;
        D2MonsterDataStrc* pMonsterData;
        D2ObjectDataStrc* pObjectData;
        D2MissileDataStrc* pMissileData;
    };
    unsigned char nAct;
    unsigned char pad0x19[0x3];
    D2DrlgActStrc* pDrlgAct;
    D2SeedStrc pSeed;
    unsigned int dwInitSeed;
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
    D2AnimSeqTxt* pAnimSeq;
    int dwSeqFrameCount;
    int dwSeqFrame;
    unsigned int dwSeqSpeed;
    int dwSeqMode;
    int nSeqCurrentFramePrecise;
    int dwFrameCountPrecise;
    short wAnimSpeed;
    unsigned char nActionFrame;
    unsigned char pad0x4F;
    D2AnimDataRecordStrc* pAnimData;
    D2UnitGfxDataStrc* pGfxData;
    D2UnitGfxDataStrc* pGfxDataCopy;
    D2StatListExStrc* pStatListEx;
    D2InventoryStrc* pInventory;
    union
    {
        struct // server unit
        {
            int dwInteractGUID;
            int dwInteractType;
            unsigned char nInteract;
            unsigned char pad0x6D;
            unsigned short nUpdateType;
            D2UnitStrc* pUpdateUnit;
            D2QuestChainStrc* pQuestEventList;
            unsigned char bSparkChest;
            D2TimerArgStrc* pTimerArg;
            D2GameStrc* pGame;
            unsigned char unused0x84[0xC];
            D2UnitEventStrc* pSrvUnitEventsList;
        };
        struct // client unit
        {
            D2GfxLightStrc* pLight;
            int dwStartLight;
            int nPaletteIndex;
            unsigned char bUnitSfx;
            int dwSfxMode;
            void* pUnitSfxData;
            unsigned int dwSfxTicks;
            unsigned int dwSfxAsyncTicks;
            unsigned int dwSfxStepTicks;
            int bHasActiveSound;
            unsigned short nLastClickX;
            unsigned short nLastClickY;
            D2CltUnitEventStrc* pCltTimerList;
        };
    };
    int dwOwnerType;
    int dwOwnerGUID;
    int dwKillerType;
    int dwKillerGUID;
    D2HoverTextStrc* pHoverText;
    D2SkillListStrc* pSkills;
    D2CombatStrc* pCombat;
    int dwLastHitClass;
    unsigned char unused0xB4[0x4];
    unsigned int dwDropItemCode;
    unsigned char unused0xBC[0x8];
    unsigned int dwFlags;
    unsigned int dwFlagEx;
    void* pUnused0xCC;
    int dwNodeIndex;
    unsigned int dwTickCount;
    union
    {
        unsigned int dwSrvTickCount;
        D2PacketListStrc* pPacketList;
    };
    D2EventTimerStrc* pTimer;
    D2UnitStrc* pChangeNextUnit;
    D2UnitStrc* pListNext;
    D2UnitStrc* ptRoomNext;
    D2UnitPacketListStrc* pMsgFirst;
    D2UnitPacketListStrc* pMsgLast;
};


D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* ptUnit);   // 0x000000014034B440
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750


// 0x0000000140555270
int SKILLS_SrvSt14_Hydra(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return 0;
    }

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    D2ActiveRoomStrc* pTargetRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (!pTargetRoom)
    {
        return 0;
    }

    if (DUNGEON_IsRoomInTown(pTargetRoom))
    {
        return 0;
    }

    return 1;
}
