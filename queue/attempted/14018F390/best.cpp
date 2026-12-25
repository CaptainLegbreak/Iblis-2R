// 0x000000014018F390  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's SKILLSBAR_ResetLeapCollision (1.14d 0x004C8B80, Source/D2Client/SKILLS/SkillsBar.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2AnimDataRecordStrc;
struct D2AnimSeqTxt;
struct D2ClientStrc;
struct D2CltUnitEventStrc;
struct D2CombatStrc;
struct D2CoordStrc;
struct D2DrlgActStrc;
struct D2DrlgCoordsStrc;
struct D2DrlgDeleteStrc;
struct D2DrlgRoomStrc;
struct D2DrlgRoomTilesStrc;
struct D2DynamicPathStrc;
struct D2EventTimerStrc;
union D2FP32_16;
struct D2GameStrc;
struct D2HoverTextStrc;
struct D2InventoryStrc;
struct D2ItemDataStrc;
struct D2MissileDataStrc;
struct D2MonsterDataStrc;
struct D2ObjectDataStrc;
struct D2PacketListStrc;
struct D2PathPointStrc;
struct D2PlayerDataStrc;
struct D2QuestChainStrc;
struct D2R01LightStrc;
struct D2RoomCollisionGridStrc;
union D2SeedStrc;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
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
typedef int D2C_UnitTypes;
const int UNIT_PLAYER = 0;
const int UNIT_MISSILE = 3;
const int UNIT_TYPES_COUNT = 6;

union D2FP32_16
{
    struct
    {
        unsigned short wOffsetX;
        unsigned short wPosX;
        unsigned short wOffsetY;
        unsigned short wPosY;
    };
    struct
    {
        unsigned int dwPrecisionX;
        unsigned int dwPrecisionY;
    };
};
struct D2CoordStrc
{
    int nX;
    int nY;
};
struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
struct D2DynamicPathStrc
{
    union
    {
        D2FP32_16 tGameCoords;
        struct
        {
            unsigned short wOffsetX;
            unsigned short wPosX;
            unsigned short wOffsetY;
            unsigned short wPosY;
        };
        struct
        {
            unsigned int dwPrecisionX;
            unsigned int dwPrecisionY;
        };
    };
    int dwClientCoordX;
    int dwClientCoordY;
    D2PathPointStrc tTargetCoord;
    D2PathPointStrc tPrevTargetCoord;
    D2PathPointStrc tFinalTargetCoord;
    D2ActiveRoomStrc* pRoom;
    D2ActiveRoomStrc* pPreviousRoom;
    int dwCurrentPointIdx;
    int dwPathPoints;
    void* unused0x2C;
    D2UnitStrc* pUnit;
    unsigned int dwFlags;
    unsigned int nStepCounter;
    unsigned int eType;
    unsigned int ePrevType;
    unsigned int dwUnitSize;
    unsigned int dwCollisionPattern;
    unsigned int nFootprintCollisionMask;
    unsigned int nMoveTestCollisionMask;
    unsigned short nCollidedWithMask;
    unsigned short pad0x56;
    D2UnitStrc* hTarget;
    unsigned int dwTargetType;
    unsigned int dwTargetId;
    unsigned char nDirection;
    unsigned char nNewDirection;
    unsigned char nDiffDirection;
    unsigned char nSpeedParam;
    unsigned char dwSpeed;
    unsigned char unused0x69;
    D2CoordStrc tDirectionVector;
    D2CoordStrc tVelocityVector;
    unsigned char pad0x7A[2];
    int dwVelocity;
    unsigned int nPreviousVelocity;
    int dwMaxVelocity;
    int dwAcceleration;
    int dwAccelerationsCounter;
    unsigned char nDist;
    unsigned char bDistMax;
    unsigned char nIDAStarInitFScore;
    unsigned char nStepNum;
    unsigned char nDistance;
    unsigned char pad0x95[3];
    int nDirOffset;
    D2PathPointStrc PathPoints[78];
    int nSavedStepsCount;
    D2PathPointStrc SavedSteps[10];
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;
    D2SkillStrc* pLeftSkill;
    D2SkillStrc* pRightSkill;
    D2SkillStrc* pUsedSkill;
    void* pLight;
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;
    D2SkillStrc* pNextSkill;
    int dwSkillMode;
    unsigned int dwFlags;
    int nExportValues[2];
    unsigned int nXpos;
    unsigned int nYpos;
    unsigned int nPar3;
    unsigned int nPar4;
    int nSkillLevel;
    int nLevelBonus;
    int nQuantity;
    int nOwnerGUID;
    int nCharges;
    int bExcludeFromHighestLevelLookup;
};
struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;
    int nTargetX;
    int nTargetY;
    union
    {
        struct
        {
            int nXPos;
            int nYPos;
        };
        D2CoordStrc tGameCoords;
    };
    int unused0x14[2];
    unsigned char nDirection;
    unsigned char bRoomNeedsUpdate;
    unsigned char pad0x1E[2];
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
            D2R01LightStrc* pLight;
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

#define UNIT_INVALID 6
#define UNIT_ITEM 4
#define UNIT_MONSTER 1
#define UNIT_OBJECT 2
#define UNIT_TILE 5

#ifndef UNIT_INVALID
#define UNIT_INVALID 6
#endif
#ifndef UNIT_ITEM
#define UNIT_ITEM 4
#endif
#ifndef UNIT_MONSTER
#define UNIT_MONSTER 1
#endif
#ifndef UNIT_OBJECT
#define UNIT_OBJECT 2
#endif
#ifndef UNIT_TILE
#define UNIT_TILE 5
#endif
void COLLISION_ResetMaskWithPattern(D2ActiveRoomStrc* pRoom, int nX, int nY, int nCollisionPattern, int nMask);   // 0x00000001402649E0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* ptUnit);   // 0x0000000140237CA0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x0000000140226030
void CUNIT_SetUnitPosition(D2UnitStrc* pUnit, int nX, int nY, int nFlags);   // 0x00000001400678E0
void SKILLSBAR_EndLeapPath(D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014018EA50

static int PATH_GetXPosition(D2DynamicPathStrc* hPath);
inline int CLIENTS_GetUnitXInline(D2UnitStrc* pUnit);
static int PATH_GetYPosition(D2DynamicPathStrc* hPath);
inline int CLIENTS_GetUnitYInline(D2UnitStrc* pUnit);
static unsigned int PATH_GetFootprintCollisionMaskExported(D2DynamicPathStrc* pDynamicPath);
static int SKILLS_GetParam1(D2SkillStrc* ptSkill);
static int SKILLS_GetParam2(D2SkillStrc* ptSkill);
static D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pSkillList);
static D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* hUnit);

static int PATH_GetXPosition(D2DynamicPathStrc* hPath)
{
    D2_ASSERT(hPath);

    return hPath->tGameCoords.wPosX;
}
inline int CLIENTS_GetUnitXInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    }
    return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
}
static int PATH_GetYPosition(D2DynamicPathStrc* hPath)
{
    D2_ASSERT(hPath);

    return hPath->tGameCoords.wPosY;
}
inline int CLIENTS_GetUnitYInline(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    }
    return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
}
static unsigned int PATH_GetFootprintCollisionMaskExported(D2DynamicPathStrc* pDynamicPath)
{
    if (!pDynamicPath)
    {
        return 0xFFFF;
    }
    return pDynamicPath->nFootprintCollisionMask;
}
static int SKILLS_GetParam1(D2SkillStrc* ptSkill)
{
    D2_ASSERT(ptSkill);

    return ptSkill->nXpos;
}
static int SKILLS_GetParam2(D2SkillStrc* ptSkill)
{
    D2_ASSERT(ptSkill);

    return ptSkill->nYpos;
}
static D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pSkillList)
{
    if (!pSkillList)
    {
        return 0;
    }

    return pSkillList->pUsedSkill;
}
static D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* hUnit)
{
    D2_ASSERT(hUnit);
    return SKILLS_GetUsedSkillFromSkillList(hUnit->pSkills);
}

// 0x000000014018F390
void SKILLSBAR_ResetLeapCollision(D2UnitStrc* pUnit)
{
    D2DynamicPathStrc* const pPath = pUnit->pDynamicPath;
    const int nFootprint = PATH_GetFootprintCollisionMaskExported(pPath);
    const int nUnitType = pUnit ? pUnit->dwUnitType : UNIT_INVALID;
    const int nMask = nUnitType == UNIT_MONSTER ? 0x100 : 0x80;
    if (nFootprint == nMask)
        return;

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    const int nX = pSkill ? SKILLS_GetParam1(pSkill) : CLIENTS_GetUnitXInline(pUnit);
    const int nY = pSkill ? SKILLS_GetParam2(pSkill) : CLIENTS_GetUnitYInline(pUnit);
    COLLISION_ResetMaskWithPattern(UNITS_GetRoom(pUnit), nX, nY, PATH_GetUnitCollisionPattern(pUnit), nMask);
    CUNIT_SetUnitPosition(pUnit, nX, nY, 0);
    SKILLSBAR_EndLeapPath(pUnit, nX, nY);
}
