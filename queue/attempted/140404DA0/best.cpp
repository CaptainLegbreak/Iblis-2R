// 0x0000000140404DA0  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's MISSMODE_SrvDmgHitHandler (1.14d 0x005ADF10, Source/D2Game/MISSILES/MissMode.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"
extern "C" void* memset(void* pDst, int nValue, unsigned __int64 nSize);

struct D2ActiveRoomStrc;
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
struct D2DrlgCoordsStrc;
struct D2DrlgDeleteStrc;
struct D2DrlgEnvironmentStrc;
struct D2DrlgRoomStrc;
struct D2DrlgRoomTilesStrc;
struct D2DrlgStrc;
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
struct D2MemPoolBlockStrc;
struct D2MemPoolRecStrc;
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
struct D2PoolRecordStrc;
struct D2PoolSystemStrc;
struct D2PropertiesTxt;
struct D2QuestChainStrc;
struct D2QuestInfoStrc;
struct D2R01LightStrc;
struct D2RoomCollisionGridStrc;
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
struct Damage;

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
typedef int D2C_M187TrapConstants;
const int STAT_LEVEL = 12;
const int STAT_MINDAMAGE = 21;
const int STAT_MAXDAMAGE = 22;
const int STAT_FIREMINDAM = 48;
const int STAT_FIREMAXDAM = 49;
const int STAT_LIGHTMINDAM = 50;
const int STAT_LIGHTMAXDAM = 51;
const int STAT_POISONMINDAM = 57;
const int STAT_POISONMAXDAM = 58;
const int STAT_POISONLENGTH = 59;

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
struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int dwPhysDamage;
    int dwEnDmgPct;
    int dwFireDamage;
    int dwBurnDamage;
    int dwBurnLen;
    int dwLtngDamage;
    int dwMagDamage;
    int dwColdDamage;
    int dwPoisDamage;
    int dwPoisLen;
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
typedef void (* ACTCALLBACKFN)(D2ActiveRoomStrc* pRoom);
struct D2DrlgActStrc
{
    int bHasPendingUnitListUpdates;
    D2DrlgEnvironmentStrc* pEnvironment;
    int nTownId;
    unsigned int dwInitSeed;
    D2ActiveRoomStrc* pRoom;
    unsigned char nAct;
    unsigned char pad0x15;
    unsigned short pad0x16;
    void* pTileData[12];
    D2DrlgStrc* pDrlg;
    ACTCALLBACKFN pfnActCallBack;
    int bClient;
    int bHasPendingRoomsUpdates;
    int bHasPendingRoomDeletions;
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
typedef void(* EventTimerCallback)(D2GameStrc*, D2UnitStrc*, int, int, int);
typedef void (* MISSILESRVDMGFN)(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);
typedef int(* MISSILESRVHITFN)(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit);

#define ROOMFLAG_4 0x00000004
#define STAT_ITEM_PIERCE 156
#define STAT_SKILL_PIERCE 166
#define STAT_TOHIT 19

#ifndef ROOMFLAG_4
#define ROOMFLAG_4 0x00000004
#endif
#ifndef STAT_ITEM_PIERCE
#define STAT_ITEM_PIERCE 156
#endif
#ifndef STAT_SKILL_PIERCE
#define STAT_SKILL_PIERCE 166
#endif
#ifndef STAT_TOHIT
#define STAT_TOHIT 19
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
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // TODO: D2R address
int STATES_CheckState(D2UnitStrc*, int);   // TODO: D2R address
int MISSILE_CheckUnitIfOwner(D2UnitStrc* pMissile, D2UnitStrc* pUnit);   // TODO: D2R address
void MISSILE_SetOwner(D2UnitStrc* pMissile, D2UnitStrc* pOwner);   // TODO: D2R address
int SUNIT_AreUnitsHostile(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140379B10
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // TODO: D2R address
extern int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*,int,int);   // TODO: D2R address
int SUNITDMG_IsHitSuccessful(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, int bMissile);   // 0x000000014039B7E0
extern int SUNITEVENT_Trigger(D2GameStrc*,int,D2UnitStrc*,D2UnitStrc*,Damage*);   // TODO: D2R address
void MISSMODE_FillDamageParams(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x00000001403EFEE0
void MISSMODE_ApplyDamageFlagsAndTargetAc(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x00000001403EFA90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* ptUnit);   // 0x000000014027EBF0
void COLLISION_ResetMaskWithSize(D2ActiveRoomStrc* pRoom, int nX, int nY, int nUnitSize, unsigned short nMask);   // TODO: D2R address
int CLIENTS_GetUnitX(D2UnitStrc* pUnit);   // TODO: D2R address
int CLIENTS_GetUnitY(D2UnitStrc* pUnit);   // TODO: D2R address
int UNITS_GetUnitSizeX(D2UnitStrc* pUnit);   // TODO: D2R address
extern const unsigned int gdwBitMasks[];   // TODO: D2R address
extern int gnMissileSrvHitFnCount;   // TODO: D2R address
extern MISSILESRVHITFN gpfMissileSrvHitFn[];   // TODO: D2R address
extern int gnMissileSrvDmgFnCount;   // TODO: D2R address
extern MISSILESRVDMGFN gpfnMissileSrvDmgFunctions[];   // TODO: D2R address
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayerArg);   // 0x0000000140254410
void D2COMMON_10475_PostStatToStatList(D2UnitStrc* pUnit, D2StatListStrc* pStatList, int bResetFlag);   // TODO: D2R address
void EVENT_ScheduleTimer(D2UnitStrc* pUnit, EventTimerCallback pCallback, int nCustomId, int nCustomParam, D2GameStrc* pGame, int nEventType, int nExpireFrame);   // 0x0000000140336310
void MISSMODE_ToggleStateOff(D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // TODO: D2R address
void STATLIST_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
void* ERRORMANAGER_PoolAlloc(D2PoolSystemStrc* pSystem, int nSize, const char* szFile, int nLine);   // 0x00000001407D0100
void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...);   // 0x00000001407C0590
extern int gbUsePools;   // TODO: D2R address

inline D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nMissileId);
static int MISSMODE_GetPierceFlags(D2UnitStrc* pMissile);
static int MISSMODE_IsUnitTypeValidForMissileMode(int nMissileMode, D2UnitStrc* pUnit);
static void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam);
static inline D2MissilesTxt* SKILLS_GetMissilesTxtRecord(unsigned char nDataSet, int nMissileId);
static int D2Common_10084(D2ActiveRoomStrc* pRoom);
static D2UnitStrc** DUNGEON_GetUnitUpdateListFromRoom(D2ActiveRoomStrc* pRoom, int bUpdate);
static void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);
static void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);
static void* FOG_AllocPool(int nSize, const char* szFile, int nLine, int n0);
static D2StatListStrc* STATLIST_AllocStatList(unsigned int fFilter, unsigned int dwTimeout, int nUnitType, int nUnitGUID);
static void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveFunc pfStatRemove);
static void STATLIST_SetState(D2StatListStrc* pStatList, int nState);
static D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* hUnit);
static void MISSMODE_SetJustHitState(D2UnitStrc* pMissile, D2UnitStrc* pUnit);

inline D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nDataSet, int nMissileId)
{
    if (nMissileId >= 0 && nMissileId < DATATBLS_GetDataTables(nDataSet)->nMissilesTxtRecordCount)
    {
        return &DATATBLS_GetDataTables(nDataSet)->pMissilesTxt[nMissileId];
    }
    return 0;
}
static int MISSMODE_GetPierceFlags(D2UnitStrc* pMissile)
{
    int nResult = 3;

    D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(UNITS_GetDataSet(pMissile), pMissile ? pMissile->dwClassId : -1);
    if (pMissilesTxtRecord->nMissileFlags[2 >> 3] & gdwBitMasks[2 & 7])
    {
        const int nPierceIndex = STATLIST_UnitGetStatValue(pMissile, 328, 0);
        if (nPierceIndex)
        {
            nResult = 2;
            STATLIST_SetUnitStat(pMissile, 328, nPierceIndex - 1, 0);
        }
    }

    return nResult;
}
static int MISSMODE_IsUnitTypeValidForMissileMode(int nMissileMode, D2UnitStrc* pUnit)
{
    const int nUnitType = !pUnit ? 6 : pUnit->dwUnitType;
    switch (nMissileMode)
    {
    case 0:
        return 0;
    case 1:
        if (nUnitType != 0)
            return 0;
        break;
    case 2:
        if (nUnitType != 1)
            return 0;
        break;
    case 3:
        return 1;
    }
    return 1;
}
static void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam)
{
    EVENT_ScheduleTimer(pUnit, 0, nCustomId, nCustomParam, pGame, nEventType, nExpireFrame);
}
static inline D2MissilesTxt* SKILLS_GetMissilesTxtRecord(unsigned char nDataSet, int nMissileId)
{
    if (nMissileId >= 0 && nMissileId < DATATBLS_GetDataTables(nDataSet)->nMissilesTxtRecordCount)
    {
        return &DATATBLS_GetDataTables(nDataSet)->pMissilesTxt[nMissileId];
    }
    return 0;
}
static int D2Common_10084(D2ActiveRoomStrc* pRoom)
{
    return pRoom->dwFlags & ROOMFLAG_4;
}
static D2UnitStrc** DUNGEON_GetUnitUpdateListFromRoom(D2ActiveRoomStrc* pRoom, int bUpdate)
{
    D2_ASSERT(pRoom);

    if (bUpdate)
    {
        pRoom->pAct->bHasPendingUnitListUpdates = 1;
    }

    return &pRoom->pUnitUpdate;
}
static void UNITROOM_RefreshUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom && !D2Common_10084(pRoom) && !(pUnit->dwFlags & 0x2000))
    {
        pUnit->dwFlags |= 0x2000;

        D2UnitStrc** ppUnitFirst = DUNGEON_GetUnitUpdateListFromRoom(pRoom, 1);
        D2_ASSERT(ppUnitFirst);

        pUnit->pChangeNextUnit = *ppUnitFirst;
        *ppUnitFirst = pUnit;
    }
}
static void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet)
{
    if (nState >= 0 && nState < DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStatesTxtRecordCount)
    {
        STATLIST_ToggleState(pUnit, nState, bSet);
        UNITROOM_RefreshUnit(pUnit);
    }
}
static void* FOG_AllocPool(int nSize, const char* szFile, int nLine, int n0)
{
    void* pMemory = ERRORMANAGER_PoolAlloc(gbUsePools ? nullptr : 0, nSize, szFile, nLine);
    if (!pMemory)
    {
        ERRORMANAGER_RaiseErrorReport(2, szFile, nLine, "");
    }
    return pMemory;
}
static D2StatListStrc* STATLIST_AllocStatList(unsigned int fFilter, unsigned int dwTimeout, int nUnitType, int nUnitGUID)
{
    D2StatListStrc* pStatList = (D2StatListStrc*)FOG_AllocPool(0x3C, ".\\Stats\\StatsEx.cpp", 1386, 0);
    memset(pStatList, 0x00, 0x3C);

    pStatList->dwOwnerType = nUnitType;
    pStatList->dwOwnerId = nUnitGUID;
    pStatList->dwFlags = fFilter;
    pStatList->dwExpireFrame = dwTimeout;

    return pStatList;
}
static void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveFunc pfStatRemove)
{
    if (pStatList)
    {
        pStatList->fpStatRemove = pfStatRemove;
    }
}
static void STATLIST_SetState(D2StatListStrc* pStatList, int nState)
{
    if (pStatList)
    {
        pStatList->dwStateNo = nState;
    }
}
static D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* hUnit)
{
    D2_ASSERT(hUnit);

    return hUnit->pGame;
}
static void MISSMODE_SetJustHitState(D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    D2MissilesTxt* pTxt = pMissile ? SKILLS_GetMissilesTxtRecord(UNITS_GetDataSet(pMissile), pMissile->dwClassId) : 0;
    if (!pTxt->nNextHit || !pUnit)
        return;

    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pMissile);
    const int nDelay = pTxt->nNextDelay + pGame->dwGameFrame;
    D2StatListStrc* pStatList = STATLIST_AllocStatList(2, nDelay, pUnit->dwUnitType, pUnit->dwUnitId);
    if (!pStatList)
        return;

    EVENT_SetEvent(pGame, pUnit, 0xC, nDelay, 0, 0);
    STATLIST_SetState(pStatList, STATE_JUSTHIT);
    STATLIST_SetStatRemoveCallback(pStatList, MISSMODE_ToggleStateOff);
    D2COMMON_10475_PostStatToStatList(pUnit, pStatList, 1);
    STATES_ToggleState(pUnit, 0x56, 1);
}

// 0x0000000140404DA0
int MISSMODE_SrvDmgHitHandler(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, int bForceCollision)
{
    D2MissilesTxt* pTxt;
    if (!pMissile || pMissile->dwClassId < 0 || pMissile->dwClassId >= DATATBLS_GetDataTables(UNITS_GetDataSet(pMissile))->nMissilesTxtRecordCount)
        pTxt = 0;
    else
        pTxt = &DATATBLS_GetDataTables(UNITS_GetDataSet(pMissile))->pMissilesTxt[pMissile->dwClassId];

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    int nHitResult = 2;
    int nPierceFlags = 3;
    if (pTxt->nMissileFlags[0] & gdwBitMasks[1])
    {
        nHitResult = 0;
    }

    if (pUnit)
    {
        if ((pTxt->nNextHit && STATES_CheckState(pUnit, STATE_JUSTHIT)) || MISSILE_CheckUnitIfOwner(pMissile, pUnit))
        {
            return 1;
        }

        MISSILE_SetOwner(pMissile, pUnit);
        if (!MISSMODE_IsUnitTypeValidForMissileMode(!pMissile ? 0 : pMissile->dwMissileMode, pUnit))
        {
            return 1;
        }

        if (pOwner && !SUNIT_AreUnitsHostile(pGame, pOwner, pUnit) && !pTxt->nCollideFriend)
        {
            return 1;
        }
    }

    if (pOwner && pUnit && (pTxt->nMissileFlags[0] & gdwBitMasks[2])
        && (STATLIST_UnitGetStatValue(pOwner, STAT_SKILL_PIERCE, 0) || STATLIST_UnitGetItemStatOrSkillStatValue(pOwner, STAT_ITEM_PIERCE, 0)))
    {
        nPierceFlags = MISSMODE_GetPierceFlags(pMissile);
    }

    if (pTxt->nCollideKill)
    {
        nHitResult |= 1;
    }

    if (pUnit)
    {
        if (pTxt->nToHit)
        {
            int nToHit = 0;
            if (pMissile)
            {
                nToHit = STATLIST_UnitGetStatValue(pMissile, STAT_TOHIT, 0);
            }

            if (!SUNITDMG_IsHitSuccessful(pOwner, pUnit, nToHit, 1))
            {
                MISSMODE_SetJustHitState(pMissile, pUnit);
                SUNITEVENT_Trigger(pGame, 0, pUnit, pMissile, 0);
                if (pTxt->nAlwaysExplode)
                {
                    const short nHitFunc = pTxt->wSrvHitFunc;
                    if (nHitFunc > 0 && nHitFunc < gnMissileSrvHitFnCount)
                    {
                        if (gpfMissileSrvHitFn[nHitFunc](pGame, pMissile, pUnit) & 4)
                        {
                            return 1;
                        }
                    }
                }
                return 2;
            }
        }
    }
    else if (!bForceCollision && !pTxt->nAlwaysExplode)
    {
        goto finish_collision;
    }

    if (nPierceFlags & 2)
    {
        MISSMODE_SetJustHitState(pMissile, pUnit);
        SUNITEVENT_Trigger(pGame, 0, pUnit, pMissile, 0);
        const short nHitFunc = pTxt->wSrvHitFunc;
        if (nHitFunc > 0 && nHitFunc < gnMissileSrvHitFnCount)
        {
            nHitResult = gpfMissileSrvHitFn[nHitFunc](pGame, pMissile, pUnit);
            if (nHitResult & 4)
            {
                return 1;
            }
        }
    }

    if (pUnit && (nHitResult & 2))
    {
        D2DamageStrc tDamage;
        MISSMODE_FillDamageParams(pGame, pOwner, pMissile, pUnit, &tDamage);
        const short nDmgFunc = pTxt->wSrvDmgFunc;
        if (nDmgFunc > 0 && nDmgFunc < gnMissileSrvDmgFnCount)
        {
            gpfnMissileSrvDmgFunctions[nDmgFunc](pGame, pMissile, pUnit, &tDamage);
        }
        MISSMODE_ApplyDamageFlagsAndTargetAc(pGame, pMissile, pUnit, &tDamage);
    }

finish_collision:
    if (((nHitResult & 1) || bForceCollision) && (nPierceFlags & 1))
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
        if (pRoom)
        {
            COLLISION_ResetMaskWithSize(pRoom, CLIENTS_GetUnitX(pMissile), CLIENTS_GetUnitY(pMissile), UNITS_GetUnitSizeX(pMissile), 0x40);
        }
        return 2;
    }
    return 1;
}
