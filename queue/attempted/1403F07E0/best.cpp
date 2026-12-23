// 0x00000001403F07E0  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's MISSMODE_GetDamageValue (1.14d 0x005A8C70, Source/D2Game/MISSILES/MissMode.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2AnimDataRecordStrc;
struct D2AnimSeqTxt;
struct D2ArenaStrc;
struct D2ClientInfoStrc;
struct D2ClientStrc;
struct D2CltUnitEventStrc;
struct D2CombatStrc;
struct D2CriticalSectionStrc;
struct D2DamageStrc;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct D2EventTimerQueueStrc;
struct D2EventTimerStrc;
struct D2GameLinkStrc;
struct D2GameStrc;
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
struct D2R01LightStrc;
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
    char _pad_dwColdLen[0x118];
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
#define STAT_STAMDRAINMINDAM 64
#define STAT_STUNLENGTH 66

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
#ifndef STAT_STAMDRAINMINDAM
#define STAT_STAMDRAINMINDAM 64
#endif
#ifndef STAT_STUNLENGTH
#define STAT_STUNLENGTH 66
#endif
inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return *((const unsigned char*)pUnit + 0x1BD);
}
unsigned char MISSILE_GetElemTypeFromMissileId(unsigned char nDataSet, int nMissileId);   // 0x00000001400DD730
int MISSMODE_RollDamageValue(D2UnitStrc* pUnit, int nMinDamStat, int nMasteryStat, int nMaxDamStat);   // 0x00000001403EFB90
int STATLIST_UnitGetStatValue(unsigned char nDataSet, D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001400F94C0
extern int MONSTERS_IsDemon(D2UnitStrc*);   // 0x0000000140250F10
extern int MONSTERS_IsUndead(unsigned char nDataSet, D2UnitStrc*);   // 0x000000014006CAE0



// 0x00000001403F07E0
int MISSMODE_GetDamageValue(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage)
{
    if (!pAttacker)
    {
        return 0;
    }

    switch (MISSILE_GetElemTypeFromMissileId(UNITS_GetDataSet(pAttacker), !pAttacker ? -1 : pAttacker->dwClassId))
    {
    case 0:
    {
        pDamage->dwPhysDamage = MISSMODE_RollDamageValue(pAttacker, STAT_MINDAMAGE, -1, STAT_MAXDAMAGE);

        if (pDefender)
        {
            int nDamagePercent = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_DAMAGEPERCENT, 0);
            if (MONSTERS_IsDemon(pDefender))
            {
                nDamagePercent += STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_ITEM_DEMONDAMAGE_PERCENT, 0);
            }

            if (MONSTERS_IsUndead(UNITS_GetDataSet(pAttacker), pDefender))
            {
                nDamagePercent += STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_ITEM_UNDEADDAMAGE_PERCENT, 0);
            }

            if (nDamagePercent <= -90)
            {
                nDamagePercent = -90;
            }

            int nPhysicalBase = pDamage->dwPhysDamage;
            nDamagePercent = nPhysicalBase * nDamagePercent / 100;
            nDamagePercent += nPhysicalBase;
            pDamage->dwPhysDamage = nDamagePercent;
        }

        if (STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_ITEM_DEADLYSTRIKE, 0))
        {
            pDamage->dwPhysDamage *= 2;
            pDamage->wResultFlags |= DAMAGERESULTFLAG_CRITICALSTRIKE;
        }

        return pDamage->dwPhysDamage;
    }
    case 1:
    {
        pDamage->dwFireDamage = MISSMODE_RollDamageValue(pAttacker, STAT_FIREMINDAM, STAT_PASSIVE_FIRE_MASTERY, STAT_FIREMAXDAM);
        return pDamage->dwFireDamage;
    }
    case 2:
    {
        pDamage->dwLtngDamage = MISSMODE_RollDamageValue(pAttacker, STAT_LIGHTMINDAM, STAT_PASSIVE_LTNG_MASTERY, STAT_LIGHTMAXDAM);
        return pDamage->dwLtngDamage;
    }
    case 3:
    {
        pDamage->dwMagDamage = MISSMODE_RollDamageValue(pAttacker, STAT_MAGICMINDAM, STAT_PASSIVE_MAG_MASTERY, STAT_MAGICMAXDAM);
        return pDamage->dwMagDamage;
    }
    case 4:
    {
        pDamage->dwColdDamage = MISSMODE_RollDamageValue(pAttacker, STAT_COLDMINDAM, STAT_PASSIVE_COLD_MASTERY, STAT_COLDMAXDAM);
        pDamage->dwColdLen = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_COLDLENGTH, 0);
        return pDamage->dwColdDamage;
    }
    case 5:
    {
        pDamage->dwPoisDamage = MISSMODE_RollDamageValue(pAttacker, STAT_POISONMINDAM, STAT_PASSIVE_POIS_MASTERY, STAT_POISONMAXDAM);
        pDamage->dwPoisLen = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_POISONLENGTH, 0);

        const int nPoisonCount = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_POISON_COUNT, 0);
        if (nPoisonCount > 1)
        {
            pDamage->dwPoisLen /= nPoisonCount;
        }
        return 25 * pDamage->dwPoisDamage;
    }
    case 6:
    {
        pDamage->dwLifeLeech = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_LIFEDRAINMINDAM, 0);
        return 0;
    }
    case 7:
    {
        pDamage->dwManaLeech = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_MANADRAINMINDAM, 0);
        return 0;
    }
    case 8:
    {
        pDamage->dwStamLeech = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_STAMDRAINMINDAM, 0);
        return 0;
    }
    case 9:
    {
        pDamage->dwStunLen = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_STUNLENGTH, 0);
        return 0;
    }
    case 11:
    {
        pDamage->dwBurnDamage = MISSMODE_RollDamageValue(pAttacker, STAT_BURNINGMIN, STAT_PASSIVE_FIRE_MASTERY, STAT_BURNINGMAX);
        pDamage->dwBurnLen = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_FIRELENGTH, 0);
        return 25 * pDamage->dwBurnDamage;
    }
    case 12:
    {
        pDamage->dwColdDamage = MISSMODE_RollDamageValue(pAttacker, STAT_COLDMINDAM, STAT_PASSIVE_COLD_MASTERY, STAT_COLDMAXDAM);
        pDamage->dwFrzLen = STATLIST_UnitGetStatValue(UNITS_GetDataSet(pAttacker), pAttacker, STAT_COLDLENGTH, 0);
        return pDamage->dwColdDamage;
    }
    default:
        break;
    }

    return 0;
}
