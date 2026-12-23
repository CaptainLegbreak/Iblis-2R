// 0x00000001403EFEE0  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's MISSMODE_FillDamageParams (1.14d 0x005A89A0, Source/D2Game/MISSILES/MissMode.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"
extern "C" void* memset(void* pDst, int nValue, unsigned __int64 nSize);

struct D2AnimDataRecordStrc;
struct D2AnimDataTableStrc;
struct D2AnimSeqRecordStrc;
struct D2AnimSeqTxt;
struct D2ArenaStrc;
struct D2CharStatsTxt;
struct D2ClientInfoStrc;
struct D2ClientStrc;
struct D2CltUnitEventStrc;
struct D2CombatStrc;
struct D2CompCodeTxt;
struct D2CriticalSectionStrc;
struct D2DamageStrc;
struct D2DataTablesSlotStrc;
struct D2DataTablesStrc;
struct D2DifficultyLevelsTxt;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct D2EventTimerQueueStrc;
struct D2EventTimerStrc;
struct D2ExperienceDataTbl;
struct D2GameLinkStrc;
struct D2GameStrc;
struct D2HirelingTxt;
struct D2HoverTextStrc;
struct D2InactiveUnitListStrc;
struct D2InventoryStrc;
struct D2ItemDataStrc;
struct D2ItemStatCostTxt;
struct D2ItemTypesTxt;
struct D2LevelDefBin;
struct D2LevelsTxt;
struct D2LvlPrestTxt;
struct D2MissileDataStrc;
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
struct D2MonsterRegionStrc;
struct D2NpcControlStrc;
struct D2NpcTxt;
struct D2ObjectControlStrc;
struct D2ObjectDataStrc;
struct D2OverlayTxt;
struct D2PacketListStrc;
struct D2PartyControlStrc;
struct D2PetTypeTxt;
struct D2PlayerDataStrc;
struct D2PropertiesTxt;
struct D2QuestChainStrc;
struct D2QuestInfoStrc;
struct D2R01LightStrc;
union D2SeedStrc;
struct D2SetItemsTxt;
struct D2SetsTxt;
struct D2SkillDescTxt;
struct D2SkillListStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2StatStrc;
struct D2StatesTxt;
struct D2StaticPathStrc;
struct D2SuperUniquesTxt;
struct D2TCExShortStrc;
struct D2TargetNodeStrc;
struct D2TimerArgStrc;
struct D2TxtLinkStrc;
struct D2UniqueItemsTxt;
struct D2UnitEventStrc;
struct D2UnitGfxDataStrc;
struct D2UnitPacketListStrc;
struct D2UnitStrc;

enum D2C_DamageFlags
{
    DAMAGEHITFLAG_BYPASSUNDEAD = 0x100,
    DAMAGEHITFLAG_BYPASSDEMON = 0x200,
    DAMAGEHITFLAG_BYPASSBEASTS = 0x400,
    DAMAGERESULTFLAG_CRITICALSTRIKE = 0x2000,
};
typedef int D2C_M187TrapConstants;
const int STAT_LEVEL = 12;
const int STAT_TOHIT = 19;

typedef int D2C_UnitTypes;
const int UNIT_PLAYER = 0;
const int UNIT_OBJECT = 2;
const int UNIT_MISSILE = 3;
const int UNIT_ITEM = 4;
const int UNIT_TILE = 5;
const int UNIT_TYPES_COUNT = 6;
const int UNIT_INVALID = 6;

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int dwPhysDamage;
    int dwEnDmgPct;
    char _pad_dwFireDamage[0x10];
    int dwFireDamage;
    int dwBurnDamage;
    int dwBurnLen;
    int dwLtngDamage;
    int dwMagDamage;
    int dwColdDamage;
    int dwPoisDamage;
    int dwPoisLen;
    char _pad_dwColdLen[0xD8];
    int dwColdLen;
    int dwFrzLen;
    int dwLifeLeech;
    int dwManaLeech;
    int dwStamLeech;
    int dwStunLen;
    int dwAbsLife;
    int dwDmgTotal;
    int unused0x50;
    int dwPiercePct;
    int dwDamageRate;
    int unused0x5C;
    unsigned int dwHitClass;
    unsigned char nHitClassActiveSet;
    signed char nConvType;
    unsigned short pad0x66;
    int dwConvPct;
    int nOverlay;
};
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
union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned __int64 lSeed;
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
struct D2MonStatsTxt
{
    short nId;
    short nBaseId;
    short nNextInClass;
    unsigned short wNameStr;
    unsigned short wDescStr;
    unsigned char pad0x0A[2];
    unsigned char nMonStatsFlags[4];
    union
    {
        unsigned int dwCode;
        char szCode[4];
    };
    short wMonSound;
    short wUMonSound;
    short wMonStatsEx;
    short wMonProp;
    short wMonType;
    short wAI;
    short wSpawn;
    signed char nSpawnX;
    signed char nSpawnY;
    signed char nSpawnMode;
    unsigned char pad0x25;
    short wMinion[2];
    short nMonEquipTxtRecordId;
    unsigned char nPartyMin;
    unsigned char nPartyMax;
    unsigned char rarity;
    unsigned char nMinGrp;
    unsigned char nMaxGrp;
    unsigned char nSparsePopulate;
    short nVelocity;
    short nRun;
    short nWalkAnimSpeed;
    short nRunAnimSpeed;
    short wMissiles[8];
    unsigned char nMaxChainId;
    unsigned char nChainId;
    unsigned char nAlign;
    unsigned char nTransLvl;
    unsigned char nThreat;
    unsigned char nAIdel[3];
    unsigned char nAiDist[3];
    unsigned char unused0x55;
    short wAiParam[8][3];
    unsigned short wTreasureClass[3][4];
    unsigned char nTCQuestId;
    unsigned char nTCQuestCP;
    unsigned char nDrain[3];
    unsigned char nBlock[3];
    unsigned char nCrit;
    unsigned char pad0xA7;
    short wSkillDamage;
    short nLevel[3];
    short nMinHP[3];
    short nMaxHP[3];
    short nAC[3];
    short nA1TH[3];
    short nA2TH[3];
    short nS1TH[3];
    short nExp[3];
    short nA1MinD[3];
    short nA1MaxD[3];
    short nA2MinD[3];
    short nA2MaxD[3];
    short nS1MinD[3];
    short nS1MaxD[3];
    unsigned char nElMode[3];
    unsigned char nElType[3];
    unsigned char nElPct[3][3];
    short nElMinD[3][3];
    short nElMaxD[3][3];
    short nElDur[3][3];
    short wResDm[3];
    short wResMa[3];
    short wResFi[3];
    short wResLi[3];
    short wResCo[3];
    short wResPo[3];
    signed char nColdEffect[3];
    unsigned char pad0x16B;
    unsigned char nSendSkill[4];
    short nSkill[8];
    unsigned char nSkillMode[8];
    short nSkillLevel[8];
    char nSkLvl[8];
    int nDamageRegen;
    unsigned char nSplEndDeath;
    unsigned char nSplGetModeChart;
    unsigned char nSpecialEnd;
    unsigned char nSplClientEnd;
};
struct D2StatStrc
{
    union
    {
        struct
        {
            unsigned short nLayer;
            unsigned short nStat;
        };
        int nPackedValue;
    };
    int nValue;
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

#define STAT_BURNINGMAX 317
#define STAT_BURNINGMIN 316
#define STAT_COLDLENGTH 56
#define STAT_COLDMAXDAM 55
#define STAT_COLDMINDAM 54
#define STAT_DAMAGEPERCENT 25
#define STAT_DAMAGE_VS_MONTYPE 180
#define STAT_FIRELENGTH 315
#define STAT_FIREMAXDAM 49
#define STAT_FIREMINDAM 48
#define STAT_ITEM_DEADLYSTRIKE 141
#define STAT_ITEM_DEMONDAMAGE_PERCENT 121
#define STAT_ITEM_UNDEADDAMAGE_PERCENT 122
#define STAT_LIFEDRAINMINDAM 60
#define STAT_LIGHTMAXDAM 51
#define STAT_LIGHTMINDAM 50
#define STAT_MAGICMAXDAM 53
#define STAT_MAGICMINDAM 52
#define STAT_MANADRAINMINDAM 62
#define STAT_MAXDAMAGE 22
#define STAT_MINDAMAGE 21
#define STAT_PASSIVE_COLD_MASTERY 331
#define STAT_PASSIVE_FIRE_MASTERY 329
#define STAT_PASSIVE_LTNG_MASTERY 330
#define STAT_PASSIVE_MAG_MASTERY 357
#define STAT_PASSIVE_POIS_MASTERY 332
#define STAT_POISONLENGTH 59
#define STAT_POISONMAXDAM 58
#define STAT_POISONMINDAM 57
#define STAT_POISON_COUNT 326
#define STAT_SKILL_BYPASS_BEASTS 106
#define STAT_SKILL_BYPASS_DEMONS 104
#define STAT_SKILL_BYPASS_UNDEAD 103
#define STAT_STAMDRAINMINDAM 64
#define STAT_STUNLENGTH 66
#define UNIT_MONSTER 1

#ifndef STAT_BURNINGMAX
#define STAT_BURNINGMAX 317
#endif
#ifndef STAT_BURNINGMIN
#define STAT_BURNINGMIN 316
#endif
#ifndef STAT_COLDLENGTH
#define STAT_COLDLENGTH 56
#endif
#ifndef STAT_COLDMAXDAM
#define STAT_COLDMAXDAM 55
#endif
#ifndef STAT_COLDMINDAM
#define STAT_COLDMINDAM 54
#endif
#ifndef STAT_DAMAGEPERCENT
#define STAT_DAMAGEPERCENT 25
#endif
#ifndef STAT_DAMAGE_VS_MONTYPE
#define STAT_DAMAGE_VS_MONTYPE 180
#endif
#ifndef STAT_FIRELENGTH
#define STAT_FIRELENGTH 315
#endif
#ifndef STAT_FIREMAXDAM
#define STAT_FIREMAXDAM 49
#endif
#ifndef STAT_FIREMINDAM
#define STAT_FIREMINDAM 48
#endif
#ifndef STAT_ITEM_DEADLYSTRIKE
#define STAT_ITEM_DEADLYSTRIKE 141
#endif
#ifndef STAT_ITEM_DEMONDAMAGE_PERCENT
#define STAT_ITEM_DEMONDAMAGE_PERCENT 121
#endif
#ifndef STAT_ITEM_UNDEADDAMAGE_PERCENT
#define STAT_ITEM_UNDEADDAMAGE_PERCENT 122
#endif
#ifndef STAT_LIFEDRAINMINDAM
#define STAT_LIFEDRAINMINDAM 60
#endif
#ifndef STAT_LIGHTMAXDAM
#define STAT_LIGHTMAXDAM 51
#endif
#ifndef STAT_LIGHTMINDAM
#define STAT_LIGHTMINDAM 50
#endif
#ifndef STAT_MAGICMAXDAM
#define STAT_MAGICMAXDAM 53
#endif
#ifndef STAT_MAGICMINDAM
#define STAT_MAGICMINDAM 52
#endif
#ifndef STAT_MANADRAINMINDAM
#define STAT_MANADRAINMINDAM 62
#endif
#ifndef STAT_MAXDAMAGE
#define STAT_MAXDAMAGE 22
#endif
#ifndef STAT_MINDAMAGE
#define STAT_MINDAMAGE 21
#endif
#ifndef STAT_PASSIVE_COLD_MASTERY
#define STAT_PASSIVE_COLD_MASTERY 331
#endif
#ifndef STAT_PASSIVE_FIRE_MASTERY
#define STAT_PASSIVE_FIRE_MASTERY 329
#endif
#ifndef STAT_PASSIVE_LTNG_MASTERY
#define STAT_PASSIVE_LTNG_MASTERY 330
#endif
#ifndef STAT_PASSIVE_MAG_MASTERY
#define STAT_PASSIVE_MAG_MASTERY 357
#endif
#ifndef STAT_PASSIVE_POIS_MASTERY
#define STAT_PASSIVE_POIS_MASTERY 332
#endif
#ifndef STAT_POISONLENGTH
#define STAT_POISONLENGTH 59
#endif
#ifndef STAT_POISONMAXDAM
#define STAT_POISONMAXDAM 58
#endif
#ifndef STAT_POISONMINDAM
#define STAT_POISONMINDAM 57
#endif
#ifndef STAT_POISON_COUNT
#define STAT_POISON_COUNT 326
#endif
#ifndef STAT_SKILL_BYPASS_BEASTS
#define STAT_SKILL_BYPASS_BEASTS 106
#endif
#ifndef STAT_SKILL_BYPASS_DEMONS
#define STAT_SKILL_BYPASS_DEMONS 104
#endif
#ifndef STAT_SKILL_BYPASS_UNDEAD
#define STAT_SKILL_BYPASS_UNDEAD 103
#endif
#ifndef STAT_STAMDRAINMINDAM
#define STAT_STAMDRAINMINDAM 64
#endif
#ifndef STAT_STUNLENGTH
#define STAT_STUNLENGTH 66
#endif
#ifndef UNIT_MONSTER
#define UNIT_MONSTER 1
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
void* memset(void* pDst, int nValue, unsigned int nSize);   // TODO: D2R address
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // TODO: D2R address
extern int MONSTERS_IsDemon(D2UnitStrc*);   // TODO: D2R address
extern int MONSTERS_IsUndead(D2UnitStrc*);   // TODO: D2R address
int STATLIST_CopyStats(D2UnitStrc* pUnit, int nStatId, D2StatStrc* pBuffer, int nBufferSize);   // TODO: D2R address
int SUNITDMG_CheckMonType(int nMonType1, int nMonType2);   // TODO: D2R address
unsigned int ITEMS_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x000000014005F1C0

static inline D2MonStatsTxt* GetMonStatsTxtRecord(unsigned char nDataSet, int nMonsterId);
inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor);
static inline int MISSMODE_RollDamageValue(D2UnitStrc* pUnit, int nMinDamStat, int nMasteryStat, int nMaxDamStat);

static inline D2MonStatsTxt* GetMonStatsTxtRecord(unsigned char nDataSet, int nMonsterId)
{
    if (nMonsterId >= 0 && nMonsterId < DATATBLS_GetDataTables(nDataSet)->nMonStatsTxtRecordCount)
    {
        return &DATATBLS_GetDataTables(nDataSet)->pMonStatsTxt[nMonsterId];
    }
    return 0;
}
inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
    {
        return 0;
    }

    if (nValue > 0x100000)
    {
        if (nDivisor <= (nValue >> 4))
        {
            return nMultiplier * (nValue / nDivisor);
        }
        return (int)(nValue * (__int64)nMultiplier / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
        {
            return (int)(nValue * (__int64)nMultiplier / nDivisor);
        }
        return nValue * (nMultiplier / nDivisor);
    }

    return nMultiplier * nValue / nDivisor;
}
static inline int MISSMODE_RollDamageValue(D2UnitStrc* pUnit, int nMinDamStat, int nMasteryStat, int nMaxDamStat)
{
    int nMaxDam = STATLIST_UnitGetStatValue(pUnit, nMaxDamStat, 0);
    if (nMaxDam <= 0)
    {
        return 0;
    }

    int nMinDam = STATLIST_UnitGetStatValue(pUnit, nMinDamStat, 0);
    if (nMinDam <= 0)
    {
        return 0;
    }

    if (nMinDam > nMaxDam)
    {
        const int nTemp = nMinDam;
        nMinDam = nMaxDam;
        nMaxDam = nTemp;
    }

    if (nMasteryStat != -1)
    {
        const int nMastery = STATLIST_UnitGetStatValue(pUnit, nMasteryStat, 0);
        if (nMastery)
        {
            nMinDam += DATATBLS_ApplyRatio(nMinDam, nMastery, 100);
            nMaxDam += DATATBLS_ApplyRatio(nMaxDam, nMastery, 100);
        }
    }

    return nMinDam + ITEMS_RollLimitedRandomNumber(&pUnit->pSeed, nMaxDam - nMinDam);
}

// 0x00000001403EFEE0
void MISSMODE_FillDamageParams(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage)
{
    memset(pDamage, 0x00, sizeof(*pDamage));

    pDamage->dwPhysDamage = MISSMODE_RollDamageValue(pMissile, STAT_MINDAMAGE, -1, STAT_MAXDAMAGE);
    pDamage->dwFireDamage = MISSMODE_RollDamageValue(pMissile, STAT_FIREMINDAM, STAT_PASSIVE_FIRE_MASTERY, STAT_FIREMAXDAM);
    pDamage->dwMagDamage = MISSMODE_RollDamageValue(pMissile, STAT_MAGICMINDAM, STAT_PASSIVE_MAG_MASTERY, STAT_MAGICMAXDAM);
    pDamage->dwLtngDamage = MISSMODE_RollDamageValue(pMissile, STAT_LIGHTMINDAM, STAT_PASSIVE_LTNG_MASTERY, STAT_LIGHTMAXDAM);
    pDamage->dwColdDamage = MISSMODE_RollDamageValue(pMissile, STAT_COLDMINDAM, STAT_PASSIVE_COLD_MASTERY, STAT_COLDMAXDAM);
    pDamage->dwColdLen = STATLIST_UnitGetStatValue(pMissile, STAT_COLDLENGTH, 0);
    pDamage->dwPoisDamage = MISSMODE_RollDamageValue(pMissile, STAT_POISONMINDAM, STAT_PASSIVE_POIS_MASTERY, STAT_POISONMAXDAM);
    pDamage->dwPoisLen = STATLIST_UnitGetStatValue(pMissile, STAT_POISONLENGTH, 0);

    const int nPoisonCount = STATLIST_UnitGetStatValue(pMissile, STAT_POISON_COUNT, 0);
    if (nPoisonCount > 1)
    {
        pDamage->dwPoisLen /= nPoisonCount;
    }

    pDamage->dwManaLeech = STATLIST_UnitGetStatValue(pMissile, STAT_MANADRAINMINDAM, 0);
    pDamage->dwLifeLeech = STATLIST_UnitGetStatValue(pMissile, STAT_LIFEDRAINMINDAM, 0);
    pDamage->dwStamLeech = STATLIST_UnitGetStatValue(pMissile, STAT_STAMDRAINMINDAM, 0);
    pDamage->dwBurnDamage = MISSMODE_RollDamageValue(pMissile, STAT_BURNINGMIN, STAT_PASSIVE_FIRE_MASTERY, STAT_BURNINGMAX);
    pDamage->dwBurnLen = STATLIST_UnitGetStatValue(pMissile, STAT_FIRELENGTH, 0);
    pDamage->dwStunLen = STATLIST_UnitGetStatValue(pMissile, STAT_STUNLENGTH, 0);

    if (pTarget)
    {
        int nDamagePercent = STATLIST_UnitGetStatValue(pMissile, STAT_DAMAGEPERCENT, 0);
        if (MONSTERS_IsDemon(pTarget))
        {
            nDamagePercent += STATLIST_UnitGetStatValue(pMissile, STAT_ITEM_DEMONDAMAGE_PERCENT, 0);
        }

        if (MONSTERS_IsUndead(pTarget))
        {
            nDamagePercent += STATLIST_UnitGetStatValue(pMissile, STAT_ITEM_UNDEADDAMAGE_PERCENT, 0);
        }

        if (pTarget->dwUnitType == UNIT_MONSTER)
        {
            D2MonStatsTxt* pMonStatsTxtRecord = GetMonStatsTxtRecord(UNITS_GetDataSet(pOwner), pTarget->dwClassId);
            if (pMonStatsTxtRecord && pMonStatsTxtRecord->wMonType > 0)
            {
                const int nMonType = pMonStatsTxtRecord->wMonType;
                D2StatStrc statBuffer[128];
                const int nStats = STATLIST_CopyStats(pMissile, STAT_DAMAGE_VS_MONTYPE, statBuffer, 128);
                for (int i = 0; i < nStats; ++i)
                {
                    if (SUNITDMG_CheckMonType(statBuffer[i].nLayer, nMonType))
                    {
                        nDamagePercent += statBuffer[i].nValue;
                    }
                }
            }
        }

        if (nDamagePercent <= -90)
        {
            nDamagePercent = -90;
        }

        pDamage->dwPhysDamage += nDamagePercent * pDamage->dwPhysDamage / 100;
    }

    if (STATLIST_UnitGetStatValue(pMissile, STAT_ITEM_DEADLYSTRIKE, 0))
    {
        pDamage->dwPhysDamage *= 2;
        pDamage->wResultFlags |= DAMAGERESULTFLAG_CRITICALSTRIKE;
    }

    if (STATLIST_UnitGetStatValue(pMissile, STAT_SKILL_BYPASS_UNDEAD, 0))
    {
        pDamage->dwHitFlags |= DAMAGEHITFLAG_BYPASSUNDEAD;
    }

    if (STATLIST_UnitGetStatValue(pMissile, STAT_SKILL_BYPASS_DEMONS, 0))
    {
        pDamage->dwHitFlags |= DAMAGEHITFLAG_BYPASSDEMON;
    }

    if (STATLIST_UnitGetStatValue(pMissile, STAT_SKILL_BYPASS_BEASTS, 0))
    {
        pDamage->dwHitFlags |= DAMAGEHITFLAG_BYPASSBEASTS;
    }
}
