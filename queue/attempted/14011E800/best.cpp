// 0x000000014011E800  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's MISSILE_SpawnPeriodicMissile (1.14d 0x004CE850, Source/D2Client/UNIT/Missile.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"
extern "C" void* memset(void* pDst, int nValue, unsigned __int64 nSize);

struct D2ActiveRoomStrc;
struct D2AnimDataRecordStrc;
struct D2AnimDataTableStrc;
struct D2AnimSeqRecordStrc;
struct D2AnimSeqTxt;
struct D2CharStatsTxt;
struct D2CltUnitEventStrc;
struct D2CombatStrc;
struct D2CompCodeTxt;
struct D2CoordStrc;
struct D2DataTablesSlotStrc;
struct D2DataTablesStrc;
struct D2DifficultyLevelsTxt;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct D2EventTimerStrc;
struct D2ExperienceDataTbl;
union D2FP32_16;
struct D2GameStrc;
struct D2HirelingTxt;
struct D2HoverTextStrc;
struct D2InventoryStrc;
struct D2ItemDataStrc;
struct D2ItemStatCostTxt;
struct D2ItemTypesTxt;
struct D2LevelDefBin;
struct D2LevelsTxt;
struct D2LvlPrestTxt;
struct D2MissileDataStrc;
struct D2MissileStrc;
struct D2MissilesTxt;
struct D2MonEquipTxt;
struct D2MonLvlTxt;
struct D2MonPresetTxt;
struct D2MonSoundsTxt;
struct D2MonStats2Txt;
struct D2MonStatsTxt;
struct D2MonTypeTxt;
struct D2MonUModTxt;
struct D2MonsterDataStrc;
struct D2NpcTxt;
struct D2ObjectDataStrc;
struct D2OverlayTxt;
struct D2PacketListStrc;
struct D2PathPointStrc;
struct D2PetTypeTxt;
struct D2PlayerDataStrc;
struct D2PropertiesTxt;
struct D2QuestChainStrc;
struct D2R01LightStrc;
union D2SeedStrc;
struct D2SetItemsTxt;
struct D2SetsTxt;
struct D2SkillDescTxt;
struct D2SkillListStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2StatesTxt;
struct D2StaticPathStrc;
struct D2SuperUniquesTxt;
struct D2TCExShortStrc;
struct D2TimerArgStrc;
struct D2TxtLinkStrc;
struct D2UniqueItemsTxt;
struct D2UnitEventStrc;
struct D2UnitGfxDataStrc;
struct D2UnitPacketListStrc;
struct D2UnitStrc;

typedef int D2C_UnitTypes;
const int UNIT_PLAYER = 0;
const int UNIT_MONSTER = 1;
const int UNIT_TYPES_COUNT = 6;
const int UNIT_INVALID = 6;

struct D2DataTablesStrc
{
    void* pPlayerClassTxt;
    D2TxtLinkStrc* pPlayerClassLinker;
    void* pBodyLocsTxt;
    D2TxtLinkStrc* pBodyLocsLinker;
    void* pStorePageTxt;
    D2TxtLinkStrc* pStorePageLinker;
    void* pElemTypesTxt;
    D2TxtLinkStrc* pElemTypesLinker;
    void* pHitClassTxt;
    D2TxtLinkStrc* pHitClassLinker;
    void* pMonModeTxtStub;
    D2TxtLinkStrc* pMonModeLinker;
    void* pPlrModeTxtStub;
    D2TxtLinkStrc* pPlrModeLinker;
    void* pSkillCalcTxt;
    D2TxtLinkStrc* pSkillCalcLinker;
    char* pSkillsCode;
    int nSkillsCodeSize;
    int nSkillsCodeSizeEx;
    char* pSkillDescCode;
    int nSkillDescCodeSize;
    int nSkillDescCodeSizeEx;
    void* pMissileCalcTxt;
    D2TxtLinkStrc* pMissileCalcLinker;
    char* pMissCode;
    int nMissCodeSize;
    int nMissCodeSizeEx;
    void* pSkillCode;
    D2TxtLinkStrc* pSkillCodeLinker;
    void* pEventsTxt;
    D2TxtLinkStrc* pEventsLinker;
    D2CompCodeTxt* pCompCodeTxt;
    D2TxtLinkStrc* pCompCodeLinker;
    int nCompCodeTxtRecordCount;
    void* pMonAiTxt;
    D2TxtLinkStrc* pMonAiLinker;
    int nMonAiTxtRecordCount;
    D2TxtLinkStrc* pItemsLinker;
    char* pItemsCode;
    int nItemsCodeSize;
    int nItemsCodeSizeEx;
    D2PropertiesTxt* pPropertiesTxt;
    D2TxtLinkStrc* pPropertiesLinker;
    int nPropertiesTxtRecordCount;
    D2TxtLinkStrc* pRunesLinker;
    void* pHireDescTxt;
    D2TxtLinkStrc* pHireDescLinker;
    D2StatesTxt* pStatesTxt;
    D2TxtLinkStrc* pStatesLinker;
    int nStatesTxtRecordCount;
    unsigned int* pStateMasks;
    unsigned int* fStateMasks[40];
    short* pProgressiveStates;
    short nProgressiveStates;
    unsigned char pad0x172[2];
    short* pCurseStates;
    short nCurseStates;
    unsigned char pad0x17A[2];
    short* pTransformStates;
    short nTransformStates;
    unsigned char pad0x182[2];
    short* pActionStates;
    short nActionStates;
    unsigned char pad0x18A[2];
    short* pColourStates;
    short nColourStates;
    unsigned char pad0x192[2];
    void* pSoundsTxtCodes;
    D2TxtLinkStrc* pSoundsLinker;
    int nSoundsTxtCodes;
    D2HirelingTxt* pHirelingTxt;
    int nHirelingTxtRecordCount;
    int nHirelingIds[2][256];
    D2NpcTxt* pNpcTxt;
    int nNpcTxtRecordCount;
    void* pColorsTxt;
    D2TxtLinkStrc* pColorsLinker;
    D2TxtLinkStrc* pTreasureClassExLinker;
    D2TCExShortStrc* pTreasureClassEx;
    int nTreasureClassEx;
    D2TCExShortStrc* pChestTreasureClasses[3][5][3];
    D2MonStatsTxt* pMonStatsTxt;
    D2TxtLinkStrc* pMonStatsLinker;
    int nMonStatsTxtRecordCount;
    D2MonSoundsTxt* pMonSoundsTxt;
    D2TxtLinkStrc* pMonSoundsLinker;
    int nMonSoundsTxtRecordCount;
    D2MonStats2Txt* pMonStats2Txt;
    D2TxtLinkStrc* pMonStats2Linker;
    int nMonStats2TxtRecordCount;
    void* pMonPlaceTxt;
    D2TxtLinkStrc* pMonPlaceLinker;
    int nMonPlaceTxtRecordCount;
    D2MonPresetTxt* pMonPresetTxt;
    D2MonPresetTxt* pMonPresetTxtActSections[5];
    int nMonPresetTxtActRecordCounts[5];
    D2SuperUniquesTxt* pSuperUniquesTxt;
    D2TxtLinkStrc* pSuperUniquesLinker;
    int nSuperUniquesTxtRecordCount;
    unsigned short nSuperUniqueIds[66];
    D2MissilesTxt* pMissilesTxt;
    D2TxtLinkStrc* pMissilesLinker;
    char _pad_nMissilesTxtRecordCount[0x340];
    int nMissilesTxtRecordCount;
    D2MonLvlTxt* pMonLvlTxt;
    int nMonLvlTxtRecordCount;
    D2AnimSeqTxt* pMonSeqTxt;
    D2TxtLinkStrc* pMonSeqLinker;
    int nMonSeqTxtRecordCount;
    D2AnimSeqRecordStrc* pMonSeqTable;
    int nMonSeqTableRecordCount;
    D2SkillDescTxt* pSkillDescTxt;
    D2TxtLinkStrc* pSkillDescLinker;
    int nSkillDescTxtRecordCount;
    D2SkillsTxt* pSkillsTxt;
    D2TxtLinkStrc* pSkillsLinker;
    int nSkillsTxtRecordCount;
    int* nClassSkillCount;
    int nHighestClassSkillCount;
    short* nClassSkillList;
    int nPassiveSkills;
    unsigned short* pPassiveSkills;
    D2TxtLinkStrc* pOverlayLinker;
    D2OverlayTxt* pOverlayTxt;
    int nOverlayTxtRecordCount;
    D2CharStatsTxt* pCharStatsTxt;
    int nCharStatsTxtRecordCount;
    D2ItemStatCostTxt* pItemStatCostTxt;
    D2TxtLinkStrc* pItemStatCostLinker;
    int nItemStatCostTxtRecordCount;
    short* pStatsWithDescFunc;
    int nStatsWithDescFunc;
    D2MonEquipTxt* pMonEquipTxt;
    int nMonEquipTxtRecordCount;
    D2PetTypeTxt* pPetTypeTxt;
    D2TxtLinkStrc* pPetTypeLinker;
    int nPetTypeTxtRecordCount;
    D2TxtLinkStrc* pItemTypesLinker;
    D2ItemTypesTxt* pItemTypesTxt;
    int nItemTypesTxtRecordCount;
    int nItemTypesIndex;
    unsigned int* pItemTypesEquivalenceLUTs;
    D2TxtLinkStrc* pSetsLinker;
    D2SetsTxt* pSetsTxt;
    int nSetsTxtRecordCount;
    D2TxtLinkStrc* pSetItemsLinker;
    D2SetItemsTxt* pSetItemsTxt;
    int nSetItemsTxtRecordCount;
    D2TxtLinkStrc* pUniqueItemsLinker;
    D2UniqueItemsTxt* pUniqueItemsTxt;
    int nUniqueItemsTxtRecordCount;
    D2TxtLinkStrc* pMonPropLinker;
    void* pMonPropTxt;
    int nMonPropTxtRecordCount;
    D2TxtLinkStrc* pMonTypeLinker;
    D2MonTypeTxt* pMonTypeTxt;
    int nMonTypeTxtRecordCount;
    unsigned int* pMonTypeNest;
    int nMonTypeIndex;
    D2TxtLinkStrc* pMonUModLinker;
    D2MonUModTxt* pMonUModTxt;
    int nMonUModTxtRecordCount;
    D2LevelsTxt* pLevelsTxt;
    int nLevelsTxtRecordCount;
    D2LevelDefBin* pLevelDefBin;
    D2LvlPrestTxt* pLvlPrestTxt;
    int nLvlPrestTxtRecordCount;
    int nStuff;
    int nShiftedStuff;
    D2AnimDataTableStrc* pAnimData;
    D2ExperienceDataTbl* pExperienceTxt;
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt;
    int nDifficultyLevelsTxtRecordCount;
};
struct D2CoordStrc
{
    int nX;
    int nY;
};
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
struct D2MissileDataStrc
{
    unsigned int unused0x00;
    short nStreamMissile;
    short nStreamRange;
    short nActivateFrame;
    char _pad_nSkill[0x2];
    short nSkill;
    short nLevel;
    short nTotalFrames;
    short nCurrentFrame;
    unsigned short pad0x12;
    unsigned int fFlags;
    int nOwnerType;
    int dwOwnerGUID;
    int nHomeType;
    int dwHomeGUID;
    int nTargetX;
    int nTargetY;
    void* pStream;
};
typedef void (* MissileInitFunc)(D2UnitStrc* pMissile, int nArg);
struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    int nLoops;
    unsigned int unused0x38;
    unsigned int unused0x3C;
    int nFrame;
    int nActivateFrame;
    int nAttBonus;
    int nRange;
    int nLightRadius;
    MissileInitFunc pInitFunc;
    int nInitArg;
};
struct D2MissilesTxt
{
    unsigned short wId;
    unsigned char pad0x02[2];
    unsigned char nMissileFlags[4];
    unsigned short wCltDoFunc;
    unsigned short wCltHitFunc;
    unsigned short wSrvDoFunc;
    unsigned short wSrvHitFunc;
    unsigned short wSrvDmgFunc;
    unsigned short wTravelSound;
    unsigned short wHitSound;
    unsigned short wExplosionMissile;
    short wSubMissile[3];
    short wCltSubMissile[3];
    short wHitSubMissile[4];
    short wCltHitSubMissile[4];
    short wProgSound;
    short wProgOverlay;
    int dwParam[5];
    int dwHitPar[3];
    int dwCltParam[5];
    int dwCltHitPar[3];
    int dwDmgParam[2];
    unsigned int dwSrvCalc;
    unsigned int dwCltCalc;
    unsigned int dwHitCalc;
    unsigned int dwCltHitCalc;
    unsigned int dwDmgCalc;
    unsigned char nHitClass;
    unsigned char pad0x95;
    short wRange;
    short wLevRange;
    unsigned char nVel;
    unsigned char nVelLev;
    unsigned char nMaxVel;
    unsigned char pad0x9D;
    short wAccel;
    short nAnimRate;
    short nXOffset;
    short nYOffset;
    short nZOffset;
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned char nKnockBack;
    unsigned char pad0xAF;
    int dwMinDamage;
    int dwMaxDamage;
    int dwMinLevDam[5];
    int dwMaxLevDam[5];
    int dwDmgSymPerCalc;
    unsigned char nElemType;
    unsigned char pad0xE5[3];
    int dwElemMin;
    int dwElemMax;
    int dwMinElemLev[5];
    int dwMaxElemLev[5];
    int dwElemDmgSymPerCalc;
    int nElementLength;
    int nElementLengthPerLevel[3];
    unsigned char nCltSrcTown;
    unsigned char nSrcDamage;
    unsigned char nSrcMissDmg;
    unsigned char nHoly;
    unsigned char nLight;
    unsigned char nFlicker;
    union
    {
        struct
        {
            unsigned char nRed;
            unsigned char nGreen;
            unsigned char nBlue;
        };
        unsigned char nRGB[3];
    };
    unsigned char nInitSteps;
    unsigned char nActivate;
    unsigned char nLoopAnim;
    char szCelFile[64];
    unsigned char nAnimLen;
    unsigned char pad0x179[3];
    int nRandStart;
    unsigned char nSubLoop;
    unsigned char nSubStart;
    unsigned char nSubStop;
    unsigned char nCollideType;
    unsigned char nCollision;
    unsigned char nClientCol;
    unsigned char nCollideKill;
    unsigned char nCollideFriend;
    unsigned char nNextHit;
    unsigned char nNextDelay;
    unsigned char nSize;
    unsigned char nToHit;
    unsigned char nAlwaysExplode;
    unsigned char nTrans;
    unsigned char nQty;
    unsigned char pad0x18F;
    int nSpecialSetup;
    short nSkill;
    unsigned char nHitShift;
    unsigned char unused0x197[5];
    int nDamageRate;
    unsigned char nNumDirections;
    unsigned char nAnimSpeed;
    unsigned char nLocalBlood;
    unsigned char pad0x1A3;
};
union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned __int64 lSeed;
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

#define UNIT_ITEM 4
#define UNIT_MISSILE 3
#define UNIT_OBJECT 2
#define UNIT_TILE 5

#ifndef UNIT_ITEM
#define UNIT_ITEM 4
#endif
#ifndef UNIT_MISSILE
#define UNIT_MISSILE 3
#endif
#ifndef UNIT_OBJECT
#define UNIT_OBJECT 2
#endif
#ifndef UNIT_TILE
#define UNIT_TILE 5
#endif
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// The link inlined these three: D2R keeps one set of data tables per version (1 to 3).
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return *((const unsigned char*)pUnit + 0x1BD);
}
void MISSILE_SpawnScatterMissiles(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSound, int nLevel);   // 0x000000014011E4B0
int SOUNDINST_PlaySound(int nSoundId, D2UnitStrc* pUnit, int nDelay, int nArg3, int nArg4);   // 0x000000014010F530
void* memset(void* pDst, int nValue, unsigned int nSize);   // 0x000000014156DEB0
int MISSILE_GetLevel(unsigned char nDataSet, D2UnitStrc* pMissile);   // 0x00000001400DD730
D2UnitStrc* MISSILE_CreateClientMissile(D2MissileStrc* pMissileParams);   // 0x00000001401316E0

static int MISSILE_GetSkill(D2UnitStrc* pMissile);
static inline unsigned int SEED_RollRandomNumber32(D2SeedStrc* pSeed);
static inline unsigned int ITEMS_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);
static inline int RollOffset(D2UnitStrc* pUnit, int nRange);
static int PATH_GetXPosition(D2DynamicPathStrc* hPath);
static inline int UNITS_GetXPosition(D2UnitStrc* pUnit);
static int PATH_GetYPosition(D2DynamicPathStrc* hPath);
static inline int UNITS_GetYPosition(D2UnitStrc* pUnit);

static int MISSILE_GetSkill(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return pMissile->pMissileData->nSkill;
    }
    return 0;
}
static inline unsigned int SEED_RollRandomNumber32(D2SeedStrc* pSeed)
{
    unsigned __int64 lSeed = (unsigned __int64)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}
static inline unsigned int ITEMS_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }

    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber32(pSeed) % nMax;
    }

    return SEED_RollRandomNumber32(pSeed) & (nMax - 1);
}
static inline int RollOffset(D2UnitStrc* pUnit, int nRange)
{
    return ITEMS_RollLimitedRandomNumber(&pUnit->pSeed, nRange) - nRange / 2;
}
static int PATH_GetXPosition(D2DynamicPathStrc* hPath)
{
    D2_ASSERT(hPath);

    return hPath->tGameCoords.wPosX;
}
static inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}
static int PATH_GetYPosition(D2DynamicPathStrc* hPath)
{
    D2_ASSERT(hPath);

    return hPath->tGameCoords.wPosY;
}
static inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

// 0x000000014011E800
void MISSILE_SpawnPeriodicMissile(D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMissileId, int nFrame, int nLevel)
{
    D2MissilesTxt* pMissilesTxtRecord = 0;
    if (nMissileId >= 0 && nMissileId < DATATBLS_GetDataTables(UNITS_GetDataSet(pOwner))->nMissilesTxtRecordCount)
    {
        pMissilesTxtRecord = &DATATBLS_GetDataTables(UNITS_GetDataSet(pOwner))->pMissilesTxt[nMissileId];
    }

    D2_ASSERT(pMissilesTxtRecord);
    if (!pMissilesTxtRecord)
    {
        return;
    }

    if (pMissilesTxtRecord->wCltSubMissile[0] > 0)
    {
        MISSILE_SpawnScatterMissiles(pOwner, pUnit, pMissilesTxtRecord->wCltSubMissile[0], nLevel);
    }

    if (pMissilesTxtRecord->wProgSound > 0 && nFrame == 315)
    {
        SOUNDINST_PlaySound(pMissilesTxtRecord->wProgSound, pOwner, 0, 0, 0);
    }

    if (nFrame % 2 != 0)
    {
        return;
    }

    if (nLevel < 3 && nFrame % 16 != 0)
    {
        return;
    }

    int nRange = 4;
    if (nLevel < 3)
    {
        nRange = 1;
    }
    else if (nLevel < 6)
    {
        nRange = 2;
    }
    else if (nLevel < 9)
    {
        nRange = 3;
    }

    int nOffsetX = 0;
    int nOffsetY = 0;
    if (nRange > 1)
    {
        nOffsetX = RollOffset(pUnit, nRange);
        nOffsetY = RollOffset(pUnit, nRange);
    }

    D2MissileStrc missile;
    memset(&missile, 0, sizeof(missile));
    missile.dwFlags = 1;
    missile.pOwner = pOwner;
    missile.nSkill = MISSILE_GetSkill(pUnit);
    missile.nSkillLevel = MISSILE_GetLevel(UNITS_GetDataSet(pOwner), pUnit);
    missile.nMissile = nMissileId;
    missile.nX = UNITS_GetXPosition(pUnit) + nOffsetX;
    missile.nY = UNITS_GetYPosition(pUnit) + nOffsetY;
    MISSILE_CreateClientMissile(&missile);
}
