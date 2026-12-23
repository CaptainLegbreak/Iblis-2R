// 0x0000000140336310  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's EVENT_ScheduleTimer (1.14d 0x005416B0, Source/D2Game/GAME/Event.cpp).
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
struct D2DataTablesSlotStrc;
struct D2DataTablesStrc;
struct D2DifficultyLevelsTxt;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct D2EventTimerQueueStrc;
struct D2EventTimerSlabListStrc;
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
struct D2MemPoolBlockStrc;
struct D2MemPoolRecStrc;
struct D2MissileDataStrc;
struct D2MissilesTxt;
struct D2ModStatsArrayStrc;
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
struct D2PoolRecordStrc;
struct D2PoolSystemStrc;
struct D2PropertiesTxt;
struct D2QuestChainStrc;
struct D2QuestInfoStrc;
struct D2R01LightStrc;
union D2SeedStrc;
struct D2SetItemsTxt;
struct D2SetsTxt;
struct D2SkillDescTxt;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2StatListStrc;
struct D2StatStrc;
struct D2StatesTxt;
struct D2StaticPathStrc;
struct D2StatsArrayStrc;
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

enum D2C_States
{
    STATE_NONE = 0,
    STATE_FREEZE = 1,
    STATE_POISON = 2,
    STATE_RESISTFIRE = 3,
    STATE_RESISTCOLD = 4,
    STATE_RESISTLIGHT = 5,
    STATE_RESISTMAGIC = 6,
    STATE_PLAYERBODY = 7,
    STATE_RESISTALL = 8,
    STATE_AMPLIFYDAMAGE = 9,
    STATE_FROZENARMOR = 10,
    STATE_COLD = 11,
    STATE_INFERNO = 12,
    STATE_BLAZE = 13,
    STATE_BONEARMOR = 14,
    STATE_CONCENTRATE = 15,
    STATE_ENCHANT = 16,
    STATE_INNERSIGHT = 17,
    STATE_SKILL_MOVE = 18,
    STATE_WEAKEN = 19,
    STATE_CHILLINGARMOR = 20,
    STATE_STUNNED = 21,
    STATE_SPIDERLAY = 22,
    STATE_DIMVISION = 23,
    STATE_SLOWED = 24,
    STATE_FETISHAURA = 25,
    STATE_SHOUT = 26,
    STATE_TAUNT = 27,
    STATE_CONVICTION = 28,
    STATE_CONVICTED = 29,
    STATE_ENERGYSHIELD = 30,
    STATE_VENOMCLAWS = 31,
    STATE_BATTLEORDERS = 32,
    STATE_MIGHT = 33,
    STATE_PRAYER = 34,
    STATE_HOLYFIRE = 35,
    STATE_THORNS = 36,
    STATE_DEFIANCE = 37,
    STATE_THUNDERSTORM = 38,
    STATE_LIGHTNINGBOLT = 39,
    STATE_BLESSEDAIM = 40,
    STATE_STAMINA = 41,
    STATE_CONCENTRATION = 42,
    STATE_HOLYWIND = 43,
    STATE_HOLYWINDCOLD = 44,
    STATE_CLEANSING = 45,
    STATE_HOLYSHOCK = 46,
    STATE_SANCTUARY = 47,
    STATE_MEDITATION = 48,
    STATE_FANATICISM = 49,
    STATE_REDEMPTION = 50,
    STATE_BATTLECOMMAND = 51,
    STATE_PREVENTHEAL = 52,
    STATE_CONVERSION = 53,
    STATE_UNINTERRUPTABLE = 54,
    STATE_IRONMAIDEN = 55,
    STATE_TERROR = 56,
    STATE_ATTRACT = 57,
    STATE_LIFETAP = 58,
    STATE_CONFUSE = 59,
    STATE_DECREPIFY = 60,
    STATE_LOWERRESIST = 61,
    STATE_OPENWOUNDS = 62,
    STATE_DOPPLEZON = 63,
    STATE_CRITICALSTRIKE = 64,
    STATE_DODGE = 65,
    STATE_AVOID = 66,
    STATE_PENETRATE = 67,
    STATE_EVADE = 68,
    STATE_PIERCE = 69,
    STATE_WARMTH = 70,
    STATE_FIREMASTERY = 71,
    STATE_LIGHTNINGMASTERY = 72,
    STATE_COLDMASTERY = 73,
    STATE_SWORDMASTERY = 74,
    STATE_AXEMASTERY = 75,
    STATE_MACEMASTERY = 76,
    STATE_POLEARMMASTERY = 77,
    STATE_THROWINGMASTERY = 78,
    STATE_SPEARMASTERY = 79,
    STATE_INCREASEDSTAMINA = 80,
    STATE_IRONSKIN = 81,
    STATE_INCREASEDSPEED = 82,
    STATE_NATURALRESISTANCE = 83,
    STATE_FINGERMAGECURSE = 84,
    STATE_NOMANAREGEN = 85,
    STATE_JUSTHIT = 86,
    STATE_SLOWMISSILES = 87,
    STATE_SHIVERARMOR = 88,
    STATE_BATTLECRY = 89,
    STATE_BLUE = 90,
    STATE_RED = 91,
    STATE_DEATH_DELAY = 92,
    STATE_VALKYRIE = 93,
    STATE_FRENZY = 94,
    STATE_BERSERK = 95,
    STATE_REVIVE = 96,
    STATE_ITEMFULLSET = 97,
    STATE_SOURCEUNIT = 98,
    STATE_REDEEMED = 99,
    STATE_HEALTHPOT = 100,
    STATE_HOLYSHIELD = 101,
    STATE_JUST_PORTALED = 102,
    STATE_MONFRENZY = 103,
    STATE_CORPSE_NODRAW = 104,
    STATE_ALIGNMENT = 105,
    STATE_MANAPOT = 106,
    STATE_SHATTER = 107,
    STATE_SYNC_WARPED = 108,
    STATE_CONVERSION_SAVE = 109,
    STATE_PREGNANT = 110,
    STATE_111 = 111,
    STATE_RABIES = 112,
    STATE_DEFENSE_CURSE = 113,
    STATE_BLOOD_MANA = 114,
    STATE_BURNING = 115,
    STATE_DRAGONFLIGHT = 116,
    STATE_MAUL = 117,
    STATE_CORPSE_NOSELECT = 118,
    STATE_SHADOWWARRIOR = 119,
    STATE_FERALRAGE = 120,
    STATE_SKILLDELAY = 121,
    STATE_PROGRESSIVE_DAMAGE = 122,
    STATE_PROGRESSIVE_STEAL = 123,
    STATE_PROGRESSIVE_OTHER = 124,
    STATE_PROGRESSIVE_FIRE = 125,
    STATE_PROGRESSIVE_COLD = 126,
    STATE_PROGRESSIVE_LIGHTNING = 127,
    STATE_SHRINE_ARMOR = 128,
    STATE_SHRINE_COMBAT = 129,
    STATE_SHRINE_RESIST_LIGHTNING = 130,
    STATE_SHRINE_RESIST_FIRE = 131,
    STATE_SHRINE_RESIST_COLD = 132,
    STATE_SHRINE_RESIST_POISON = 133,
    STATE_SHRINE_SKILL = 134,
    STATE_SHRINE_MANA_REGEN = 135,
    STATE_SHRINE_STAMINA = 136,
    STATE_SHRINE_EXPERIENCE = 137,
    STATE_FENRIS_RAGE = 138,
    STATE_WOLF = 139,
    STATE_BEAR = 140,
    STATE_BLOODLUST = 141,
    STATE_CHANGECLASS = 142,
    STATE_ATTACHED = 143,
    STATE_HURRICANE = 144,
    STATE_ARMAGEDDON = 145,
    STATE_INVIS = 146,
    STATE_BARBS = 147,
    STATE_WOLVERINE = 148,
    STATE_OAKSAGE = 149,
    STATE_VINE_BEAST = 150,
    STATE_CYCLONEARMOR = 151,
    STATE_CLAWMASTERY = 152,
    STATE_CLOAK_OF_SHADOWS = 153,
    STATE_RECYCLED = 154,
    STATE_WEAPONBLOCK = 155,
    STATE_CLOAKED = 156,
    STATE_QUICKNESS = 157,
    STATE_BLADESHIELD = 158,
    STATE_FADE = 159,
    STATE_SUMMONRESIST = 160,
    STATE_OAKSAGECONTROL = 161,
    STATE_WOLVERINECONTROL = 162,
    STATE_BARBSCONTROL = 163,
    STATE_DEBUGCONTROL = 164,
    STATE_ITEMSET1 = 165,
    STATE_ITEMSET2 = 166,
    STATE_ITEMSET3 = 167,
    STATE_ITEMSET4 = 168,
    STATE_ITEMSET5 = 169,
    STATE_ITEMSET6 = 170,
    STATE_RUNEWORD = 171,
    STATE_RESTINPEACE = 172,
    STATE_CORPSEEXP = 173,
    STATE_WHIRLWIND = 174,
    STATE_FULLSETGENERIC = 175,
    STATE_MONSTERSET = 176,
    STATE_DELERIUM = 177,
    STATE_ANTIDOTE = 178,
    STATE_THAWING = 179,
    STATE_STAMINAPOT = 180,
    STATE_PASSIVE_RESISTFIRE = 181,
    STATE_PASSIVE_RESISTCOLD = 182,
    STATE_PASSIVE_RESISTLTNG = 183,
    STATE_UBERMINION = 184,
};
typedef int D2C_UnitTypes;
const int UNIT_OBJECT = 2;
const int UNIT_ITEM = 4;
const int UNIT_TILE = 5;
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
struct D2EventTimerQueueStrc
{
    int nArrayIndex;
    D2EventTimerStrc* pHead[5][64];
    D2EventTimerStrc* pTail[5][64];
    D2EventTimerStrc* pInfinite[5];
    D2EventTimerStrc* pCurrent;
    D2EventTimerSlabListStrc* pSlabListHead;
};
typedef void(* EventTimerCallback)(D2GameStrc*, D2UnitStrc*, int, int, int);
struct D2EventTimerStrc
{
    unsigned char nEventType;
    unsigned char pad0x01;
    unsigned short nFlags;
    int nExpireFrame;
    D2UnitStrc* pUnit;
    int nUnitGUID;
    int nUnitType;
    int dwEventCustomId;
    int dwEventCustomParam;
    D2EventTimerStrc* pNextFreeEventTimer;
    D2EventTimerStrc* pPreviousQueuedTimer;
    D2EventTimerStrc* pNext;
    D2EventTimerStrc* pPrevious;
    EventTimerCallback pCallback;
};
struct D2EventTimerSlabListStrc
{
    D2EventTimerStrc tEventTimersStorage[600];
    D2EventTimerStrc* pFreeEventTimerListHead;
    D2EventTimerSlabListStrc* pNextSlab;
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
    char _pad_dwGameFrame[0xA4];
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
struct D2CriticalSectionStrc
{
    void* pDebugInfo;
    long nLockCount;
    long nRecursionCount;
    void* hOwningThread;
    void* hLockSemaphore;
    unsigned long nSpinCount;
};
struct D2MemPoolRecStrc
{
    D2CriticalSectionStrc tLock;
    int nBlockSize;
    int nBlocksPerChunk;
    int nChunkSize;
    int nBlocks;
    D2MemPoolBlockStrc* pFirstBlock;
    D2MemPoolBlockStrc* pLastBlock;
};
struct D2PoolSystemStrc
{
    int bFreePoolAlloc;
    D2CriticalSectionStrc tLock;
    int nPools;
    D2MemPoolRecStrc aPools[40];
    int nPoolBlocks;
    int nMaxPoolBlocks;
    D2PoolRecordStrc* pRecords;
    int* apLargeBlocks[1023];
    int nCount;
    char szName[32];
};
typedef void (* StatListRemoveFunc)(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);
struct D2StatsArrayStrc
{
    D2StatStrc* pStat;
    short nStatCount;
    short nCapacity;
};
struct D2StatListStrc
{
    D2UnitStrc* pUnit;
    int dwOwnerType;
    int dwOwnerId;
    unsigned int dwFlags;
    unsigned int dwStateNo;
    int dwExpireFrame;
    union
    {
        int dwSkillNo;
        D2SkillStrc* pSkill;
    };
    int dwSLvl;
    D2StatsArrayStrc Stats;
    D2StatListStrc* pPrevLink;
    D2StatListStrc* pNextLink;
    D2StatListExStrc* pParent;
    StatListRemoveFunc fpStatRemove;
};
typedef void (* StatListValueChangeFunc)(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nLayer_StatId, int nPreviousValue, int nNewValue);
struct D2ModStatsArrayStrc
{
    int* pStat;
    short nStatCount;
    short nCapacity;
};
struct D2StatListExStrc : public D2StatListStrc
{
    D2StatListStrc* pMyLastList;
    D2StatListStrc* pMyStats;
    D2UnitStrc* pOwner;
    D2StatsArrayStrc FullStats;
    D2ModStatsArrayStrc ModStats;
    unsigned int* StatFlags;
    StatListValueChangeFunc pfOnValueChanged;
    D2GameStrc* pGame;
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

#define STATLIST_EXTENDED 0x80000000
#define UNIT_MISSILE 3
#define UNIT_MONSTER 1
#define UNIT_PLAYER 0

#ifndef STATLIST_EXTENDED
#define STATLIST_EXTENDED 0x80000000
#endif
#ifndef UNIT_MISSILE
#define UNIT_MISSILE 3
#endif
#ifndef UNIT_MONSTER
#define UNIT_MONSTER 1
#endif
#ifndef UNIT_PLAYER
#define UNIT_PLAYER 0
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
void SUNIT_SetUninterruptable(D2UnitStrc* hUnit, int bSetUninterruptable);   // 0x000000014037A2E0
void* ERRORMANAGER_PoolAlloc(D2PoolSystemStrc* pSystem, int nSize, const char* szFile, int nLine);   // 0x00000001407D0100
void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...);   // 0x00000001407C0590
extern const int gaSlotRows[];   // TODO: D2R address
extern int gbUsePools;   // TODO: D2R address
extern const unsigned int gdwBitMasks[];   // TODO: D2R address

static void* FOG_AllocPool(int nSize, const char* szFile, int nLine, int n0);
static D2EventTimerSlabListStrc* EVENT_AllocTimerSlab(D2GameStrc* pGame);
static D2EventTimerStrc* EVENT_AllocateTimer(D2GameStrc* pGame, D2EventTimerQueueStrc* pQueue);
static D2EventTimerStrc* SUNIT_GetTimerFromUnit(D2UnitStrc* pUnit);
static void SUNIT_SetTimerOnUnit(D2UnitStrc* pUnit, D2EventTimerStrc* pTimer);
static D2EventTimerStrc* EVENT_AllocateUnitTimer(D2GameStrc* pGame, D2UnitStrc* pUnit);
static inline D2EventTimerStrc** EVENT_GetTimerListHead(D2GameStrc* pGame, int nUnitType, int nExpireFrame);
static inline D2EventTimerStrc** EVENT_GetTimerListTail(D2GameStrc* pGame, int nUnitType, int nExpireFrame);
static inline void EVENT_PushFreeTimer(D2EventTimerStrc* pTimer, D2EventTimerStrc** ppHead);
static void EVENT_InsertInfiniteTimer(EventTimerCallback pCallback, int nCustomId, int nCustomParam, D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType);
static int STATLIST_CheckState(D2UnitStrc* pUnit, int nState);
static int STATES_CheckState(D2UnitStrc* pUnit, int nState);

static void* FOG_AllocPool(int nSize, const char* szFile, int nLine, int n0)
{
    void* pMemory = ERRORMANAGER_PoolAlloc(gbUsePools ? nullptr : 0, nSize, szFile, nLine);
    if (!pMemory)
    {
        ERRORMANAGER_RaiseErrorReport(2, szFile, nLine, "");
    }
    return pMemory;
}
static D2EventTimerSlabListStrc* EVENT_AllocTimerSlab(D2GameStrc* pGame)
{
    D2EventTimerSlabListStrc* pSlab = (D2EventTimerSlabListStrc*)FOG_AllocPool(sizeof(D2EventTimerSlabListStrc), ".\\GAME\\Event.cpp", 169, 0);
    if (!pSlab)
        return 0;
    memset(pSlab, 0, sizeof(D2EventTimerSlabListStrc));
    D2EventTimerStrc* pTimer = pSlab->tEventTimersStorage;
    pSlab->pFreeEventTimerListHead = pTimer;
    for (int i = 0; i < 599; ++i)
    {
        pTimer->pNextFreeEventTimer = pTimer + 1;
        ++pTimer;
    }
    pTimer->pNextFreeEventTimer = 0;
    return pSlab;
}
static D2EventTimerStrc* EVENT_AllocateTimer(D2GameStrc* pGame, D2EventTimerQueueStrc* pQueue)
{
    D2EventTimerSlabListStrc* pSlab = pQueue->pSlabListHead;
    while (pSlab)
    {
        if (pSlab->pFreeEventTimerListHead)
            break;
        pSlab = pSlab->pNextSlab;
    }
    if (!pSlab)
    {
        pSlab = EVENT_AllocTimerSlab(pGame);
        pSlab->pNextSlab = pQueue->pSlabListHead->pNextSlab;
        pQueue->pSlabListHead->pNextSlab = pSlab;
    }
    D2EventTimerStrc* pTimer = pSlab->pFreeEventTimerListHead;
    pSlab->pFreeEventTimerListHead = pTimer->pNextFreeEventTimer;
    memset(pTimer, 0, sizeof(D2EventTimerStrc));
    return pTimer;
}
static D2EventTimerStrc* SUNIT_GetTimerFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }

    return pUnit->pTimer;
}
static void SUNIT_SetTimerOnUnit(D2UnitStrc* pUnit, D2EventTimerStrc* pTimer)
{
    if (pUnit)
    {
        pUnit->pTimer = pTimer;
    }
}
static D2EventTimerStrc* EVENT_AllocateUnitTimer(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2EventTimerQueueStrc* pQueue = pGame->pTimerQueue;
    D2EventTimerStrc* pTimer = EVENT_AllocateTimer(pGame, pQueue);
    pTimer->pUnit = pUnit;
    pTimer->pNext = SUNIT_GetTimerFromUnit(pUnit);
    if (pTimer->pNext)
    {
        pTimer->pNext->pPrevious = pTimer;
    }
    pTimer->pPrevious = 0;
    SUNIT_SetTimerOnUnit(pUnit, pTimer);
    pTimer->nUnitType = !pUnit ? 6 : pUnit->dwUnitType;
    pTimer->nUnitGUID = !pUnit ? -1 : pUnit->dwUnitId;
    pTimer->nFlags &= ~2;
    return pTimer;
}
static inline D2EventTimerStrc** EVENT_GetTimerListHead(D2GameStrc* pGame, int nUnitType, int nExpireFrame)
{
    const int nIndex = gaSlotRows[nUnitType];
    D2EventTimerQueueStrc* pQueue = pGame->pTimerQueue;
    if (nExpireFrame == -1)
    {
        return &pQueue->pInfinite[nIndex];
    }

    return &pQueue->pHead[nIndex][nExpireFrame % 64];
}
static inline D2EventTimerStrc** EVENT_GetTimerListTail(D2GameStrc* pGame, int nUnitType, int nExpireFrame)
{
    if (nExpireFrame == -1)
    {
        return 0;
    }
    return &pGame->pTimerQueue->pTail[gaSlotRows[nUnitType]][nExpireFrame % 64];
}
static inline void EVENT_PushFreeTimer(D2EventTimerStrc* pTimer, D2EventTimerStrc** ppHead)
{
    D2EventTimerStrc* pHead = *ppHead;
    pTimer->pNextFreeEventTimer = pHead;
    pTimer->pPreviousQueuedTimer = 0;
    if (pHead)
        pHead->pPreviousQueuedTimer = pTimer;
    *ppHead = pTimer;
}
static void EVENT_InsertInfiniteTimer(EventTimerCallback pCallback, int nCustomId, int nCustomParam, D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType)
{
    if (nEventType >= 15)
    {
        return;
    }

    D2EventTimerStrc* pTimer = EVENT_AllocateUnitTimer(pGame, pUnit);
    pTimer->nFlags |= 4;
    pTimer->dwEventCustomId = nCustomId;
    pTimer->nEventType = (unsigned char)nEventType;
    pTimer->nExpireFrame = -1;
    pTimer->dwEventCustomParam = nCustomParam;
    pTimer->pCallback = pCallback;
    const int nUnitType = !pUnit ? 6 : pUnit->dwUnitType;
    D2EventTimerStrc** ppFirst = &pGame->pTimerQueue->pInfinite[gaSlotRows[nUnitType]];
    EVENT_PushFreeTimer(pTimer, ppFirst);
}
static int STATLIST_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;

    D2StatListExStrc* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx)
        return 0;

    if (!(pStatListEx->dwFlags & STATLIST_EXTENDED))
        return 0;

    return pStatListEx->StatFlags[nState >> 5] & gdwBitMasks[nState & 31];
}
static int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case UNIT_PLAYER:
        case UNIT_MONSTER:
        case UNIT_MISSILE:
            if (nState >= 0 && nState < DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStatesTxtRecordCount)
            {
                return STATLIST_CheckState(pUnit, nState);
            }
            break;
        }
    }

    return 0;
}

// 0x0000000140336310
void EVENT_ScheduleTimer(D2UnitStrc* pUnit, EventTimerCallback pCallback, int nCustomId, int nCustomParam, D2GameStrc* pGame, int nEventType, int nExpireFrame)
{
    if (nEventType >= 15)
    {
        return;
    }

    if (nExpireFrame == -1)
    {
        EVENT_InsertInfiniteTimer(0, nCustomId, nCustomParam, pGame, pUnit, nEventType);
        return;
    }

    if (nExpireFrame <= pGame->dwGameFrame)
    {
        nExpireFrame = pGame->dwGameFrame + 1;
    }

    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && nEventType == 2)
    {
        if (STATES_CheckState(pUnit, STATE_UNINTERRUPTABLE))
        {
            SUNIT_SetUninterruptable(pUnit, 0);
        }
    }

    D2EventTimerStrc* pTimer = EVENT_AllocateUnitTimer(pGame, pUnit);
    pTimer->dwEventCustomId = nCustomId;
    pTimer->nEventType = (unsigned char)nEventType;
    pTimer->nExpireFrame = nExpireFrame;
    pTimer->dwEventCustomParam = nCustomParam;
    pTimer->pCallback = pCallback;

    D2EventTimerStrc** ppTail = EVENT_GetTimerListTail(pGame, pTimer->nUnitType, nExpireFrame);
    pTimer->pNextFreeEventTimer = 0;
    pTimer->pPreviousQueuedTimer = *ppTail;
    if (pTimer->pPreviousQueuedTimer)
    {
        pTimer->pPreviousQueuedTimer->pNextFreeEventTimer = pTimer;
    }
    *ppTail = pTimer;

    D2EventTimerStrc** ppHead = EVENT_GetTimerListHead(pGame, pTimer->nUnitType, pTimer->nExpireFrame);

    if (!*ppHead)
    {
        *ppHead = pTimer;
    }
}
