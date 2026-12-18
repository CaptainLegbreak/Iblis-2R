// 0x000000014038EBF0  D2Common\src\Units\UnitRoom.cpp
// Converted by tools/codex_convert.py from Iblis-Codex's UNITROOM_RefreshUnit (1.14d 0x0064C040, Source/D2Common/UNITS/UnitRoom.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2AnimDataRecordStrc;
struct D2AnimSeqTxt;
struct D2ClientStrc;
struct D2CltUnitEventStrc;
struct D2CombatStrc;
struct D2DrlgActStrc;
struct D2DrlgCoordsStrc;
struct D2DrlgDeleteStrc;
struct D2DrlgRoomStrc;
struct D2DrlgRoomTilesStrc;
struct D2DynamicPathStrc;
struct D2EventTimerStrc;
struct D2GameStrc;
struct D2GfxLightStrc;
struct D2HoverTextStrc;
struct D2InventoryStrc;
struct D2ItemDataStrc;
struct D2MissileDataStrc;
struct D2MonsterDataStrc;
struct D2ObjectDataStrc;
struct D2PacketListStrc;
struct D2PlayerDataStrc;
struct D2QuestChainStrc;
union D2SeedStrc;
struct D2SkillListStrc;
struct D2StatListExStrc;
struct D2StaticPathStrc;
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
    int nCurrentDeathIndex;
    D2DrlgDeleteStrc* pDrlgDelete;
    D2UnitStrc* pUnitUpdate;
    void* pCollisionGrid;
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
    unsigned char unk0x19[0x3];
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
    unsigned char unk0x4F;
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
            unsigned char unk0x6D;
            unsigned short nUpdateType;
            D2UnitStrc* pUpdateUnit;
            D2QuestChainStrc* pQuestEventList;
            unsigned char bSparkChest;
            D2TimerArgStrc* pTimerArg;
            D2GameStrc* pGame;
            unsigned char unk0x84[0xC];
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
    unsigned char unk0xB4[0x4];
    unsigned int dwDropItemCode;
    unsigned char unk0xBC[0x8];
    char _pad_dwFlags[0x8];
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
int D2Common_10084(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0670
D2UnitStrc** DUNGEON_GetUnitUpdateListFromRoom(D2ActiveRoomStrc* pRoom, int bUpdate);   // 0x00000001402EFDA0


// 0x000000014038EBF0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit)
{
#line 125 "D2Common\\src\\Units\\UnitRoom.cpp"
    D2_ASSERT(pUnit);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom && !D2Common_10084(pRoom) && !(pUnit->dwFlags & 0x2000))
    {
        pUnit->dwFlags |= 0x2000;

        D2UnitStrc** ppUnitFirst = DUNGEON_GetUnitUpdateListFromRoom(pRoom, 1);
#line 144 "D2Common\\src\\Units\\UnitRoom.cpp"
        D2_ASSERT(ppUnitFirst);

        pUnit->pChangeNextUnit = *ppUnitFirst;
        *ppUnitFirst = pUnit;
    }
}
