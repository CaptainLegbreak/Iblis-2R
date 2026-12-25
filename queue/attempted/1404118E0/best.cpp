// 0x00000001404118E0  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's D2GAME_SKILLS_SetSummonBaseStats (1.14d 0x005C49E0, Source/D2Game/SKILLS/SkillNec.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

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

typedef int D2C_F33QuestConstants;
const int ACT_V = 4;
const int QUEST_A1Q2_BLOODRAVEN = 2;
const int QUEST_A1Q3_MALUS = 3;
const int QUEST_A1Q4_CAIN = 4;
const int QUEST_A1Q5_COUNTESS = 5;
const int QUEST_A5Q6_BAAL = 36;
const int QUESTSTATEFLAG_A1Q2 = 2;
const int QUESTSTATEFLAG_A1Q3 = 3;
const int QUESTSTATEFLAG_A1Q4 = 4;
const int QUESTSTATEFLAG_A5Q6 = 40;
const int QFLAG_CUSTOM6 = 10;
const int ITEMQUAL_NORMAL = 2;
const int MONSTATSFLAGINDEX_ZOO = 22;

typedef int D2C_M187TrapConstants;
const int STAT_MINDAMAGE = 21;
const int STAT_MAXDAMAGE = 22;
const int STAT_FIREMINDAM = 48;
const int STAT_FIREMAXDAM = 49;
const int STAT_LIGHTMINDAM = 50;
const int STAT_LIGHTMAXDAM = 51;
const int STAT_POISONMINDAM = 57;
const int STAT_POISONMAXDAM = 58;
const int STAT_POISONLENGTH = 59;

typedef int D2C_M96ObjEvalConstants;
const int STAT_DEXTERITY = 2;
const int STAT_HITPOINTS = 6;
const int COLLIDE_MASK_PLAYER_FLYING = 2052;
const int DAMAGERESULTFLAG_SUCCESSFULHIT = 1;
const int DAMAGERESULTFLAG_GETHIT = 4;

enum D2C_Y09SummonConstants
{
    MONLVL_AC = 0,
    MONLVL_TH = 2,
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
struct D2GameLinkStrc
{
    D2GameLinkStrc* pPrevLink;
    D2GameStrc* pNext;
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
    char _pad_nGameType[0x7B];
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
struct D2MonLvlTxt
{
    union
    {
        struct
        {
            unsigned int dwAC[2][3];
            unsigned int dwTH[2][3];
            unsigned int dwHP[2][3];
            unsigned int dwDM[2][3];
            unsigned int dwXP[2][3];
        };
        int nValues[10][3];
    };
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

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
#define STAT_ARMORCLASS 31
#define STAT_LEVEL 12
#define STAT_TOHIT 19

#ifndef D2_MAX
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#endif
#ifndef D2_MIN
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef STAT_ARMORCLASS
#define STAT_ARMORCLASS 31
#endif
#ifndef STAT_LEVEL
#define STAT_LEVEL 12
#endif
#ifndef STAT_TOHIT
#define STAT_TOHIT 19
#endif
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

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
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // TODO: D2R address
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x000000014020E5D0
void STATLIST_AddUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // TODO: D2R address

inline D2MonLvlTxt* DATATBLS_GetMonLvlTxtRecord(unsigned char nDataSet, int nLevel);

inline D2MonLvlTxt* DATATBLS_GetMonLvlTxtRecord(unsigned char nDataSet, int nLevel)
{
    if (nLevel >= 0 && nLevel < DATATBLS_GetDataTables(nDataSet)->nMonLvlTxtRecordCount)
    {
        return &DATATBLS_GetDataTables(nDataSet)->pMonLvlTxt[nLevel];
    }

    return 0;
}

// 0x00000001404118E0
int D2GAME_SKILLS_SetSummonBaseStats(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nPetLevelArg, int nSkillLevel)
{
    int nPetLevel = nPetLevelArg;
    if (nPetLevelArg <= 0)
    {
        const int nUnitLevel = STATLIST_UnitGetStatValue(pUnit, STAT_LEVEL, 0);
        nPetLevel = nSkillLevel + 3 * nUnitLevel / 4;
        nPetLevel = D2_MIN(D2_MAX(nPetLevel, 1), nUnitLevel);
    }

    if (nPetLevel)
    {
        STATLIST_SetUnitStat(pPet, STAT_LEVEL, nPetLevel, 0);
    }

    if (nPetLevel >= DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nMonLvlTxtRecordCount - 1)
    {
        nPetLevel = DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nMonLvlTxtRecordCount - 1;
    }

    D2MonLvlTxt* pMonLvlTxtRecord = DATATBLS_GetMonLvlTxtRecord(UNITS_GetDataSet(pUnit), nPetLevel);
    D2_ASSERT(pMonLvlTxtRecord);
    if (!pMonLvlTxtRecord)
    {
        return 0;
    }

    const int nDifficulty = D2_MIN(D2_MAX(pGame->nDifficulty, 0), 2);
    const int nGameType = pGame->nGameType || pGame->dwGameType;
    STATLIST_AddUnitStat(pPet, STAT_ARMORCLASS, pMonLvlTxtRecord->nValues[MONLVL_AC + nGameType][nDifficulty], 0);
    STATLIST_AddUnitStat(pPet, STAT_TOHIT, pMonLvlTxtRecord->nValues[MONLVL_TH + nGameType][nDifficulty], 0);
    return 1;
}
