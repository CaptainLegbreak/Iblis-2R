// 0x000000014024B4F0  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's D2Common_11030 (1.14d 0x00647AA0, Source/D2Common/SKILLS/Skills.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2AnimDataRecordStrc;
struct D2AnimSeqTxt;
struct D2CltUnitEventStrc;
struct D2CombatStrc;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct D2EventTimerStrc;
struct D2GameStrc;
struct D2HoverTextStrc;
struct D2InventoryStrc;
struct D2ItemDataStrc;
struct D2MissileDataStrc;
struct D2MonsterDataStrc;
struct D2ObjectDataStrc;
struct D2PacketListStrc;
struct D2PlayerDataStrc;
struct D2QuestChainStrc;
struct D2R01LightStrc;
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
    unsigned char unk0x30[0x10];
    int nSkillLevel;
    int nLevelBonus;
    int nQuantity;
    int nOwnerGUID;
    int nCharges;
    int bExcludeFromHighestLevelLookup;
};
struct D2SkillsTxt
{
    short nSkillId;
    unsigned char unused0x02[2];
    unsigned char nFlags[8];
    char nCharClass;
    unsigned char unused0x0D[3];
    unsigned char nAnim;
    unsigned char nMonAnim;
    char nSeqTrans;
    unsigned char nSeqNum;
    char nAuraTargetState;
    unsigned char nSelectProc;
    unsigned char nSeqInput;
    unsigned char pad0x17;
    short nITypeA[3];
    short nITypeB[3];
    short nETypeA[2];
    short nETypeB[2];
    short wSrvStartFunc;
    short wSrvDoFunc;
    short wProgFunc[3];
    unsigned char pad0x36[2];
    unsigned int dwPrgCalc[3];
    unsigned char nPrgDamage;
    unsigned char pad0x45;
    short wSrvMissile;
    short wSrvMissileA;
    short wSrvMissileB;
    short wSrvMissileC;
    short wSrvOverlay;
    unsigned int dwAuraFilter;
    short wAuraStat[6];
    unsigned int dwAuraLenCalc;
    unsigned int dwAuraRangeCalc;
    unsigned int dwAuraStatCalc[6];
    short nAuraState;
    short wAuraTargetState;
    short wAuraEvent[3];
    short wAuraEventFunc[3];
    unsigned char wAuraTgtEvent[0x4];
    short nPassiveState;
    short nPassiveIType;
    short nPassiveStat[5];
    unsigned char pad0xA2[2];
    unsigned int dwPassiveCalc[5];
    unsigned char wPassiveEvent[0x4];
    short wSummon;
    char nPetType;
    unsigned char nSumMode;
    unsigned int dwPetMax;
    short wSumSkill[5];
    unsigned char pad0xCE[2];
    unsigned int dwSumSkCalc[5];
    short wSumUMod;
    short wSumOverlay;
    union
    {
        struct
        {
            short wAuraFunc;
            short wCltMissileA;
            short wCltMissileB;
            short wCltMissileC;
        };
        short wCltMissile[4];
    };
    short wCltMissileD;
    short wStartFunc;
    short clientDo;
    short wCltPrgFunc[3];
    short wStSound;
    short wStartSoundClass;
    short wDoSound;
    short wDoSoundA;
    short wDoSoundB;
    short wCastOverlay;
    short wTgtOverlay;
    short wTgtSound;
    short wPrgOverlay;
    short wPrgSound;
    short wCltOverlayA;
    short wCltOverlayB;
    int dwCltCalc[3];
    unsigned char nItemTarget;
    unsigned char pad0x121;
    short wItemStartSound;
    short wItemCastOverlay;
    unsigned char pad0x126[2];
    unsigned int dwPerDelay;
    short nMaxLevel;
    unsigned short wResultFlags;
    unsigned int dwHitFlags;
    unsigned int dwHitClass;
    unsigned int dwCalc[4];
    int dwParam[8];
    unsigned char nWeapSel;
    unsigned char pad0x169;
    short wItemEffect;
    short clientDoSecondary;
    unsigned char pad0x16E[2];
    unsigned int dwSkPoints;
    short wReqLevel;
    short wReqStr;
    short wReqDex;
    short wReqInt;
    short wReqVit;
    short nReqSkill[3];
    short wStartMana;
    short wMinMana;
    short nManaShift;
    short wMana;
    short wLevelMana;
    unsigned char nAttackRank;
    unsigned char nLineOfSight;
    unsigned int dwDelay;
    short wSkillDesc;
    unsigned char pad0x196[2];
    int dwToHit;
    int dwLevToHit;
    unsigned int dwToHitCalc;
    unsigned char nToHitShift;
    unsigned char nSrcDam;
    unsigned char pad0x1A6[2];
    int dwMinDam;
    int dwMaxDam;
    int dwMinLvlDam[5];
    int dwMaxLvlDam[5];
    unsigned int dwDmgSymPerCalc;
    unsigned char nEType;
    unsigned char pad0x1DD[3];
    int dwEMin;
    int dwEMax;
    int dwEMinLev[5];
    int dwEMaxLev[5];
    unsigned int dwEDmgSymPerCalc;
    int dwELen;
    int dwELevLen[3];
    unsigned int dwELenSymPerCalc;
    unsigned char nRestrict;
    unsigned char pad0x229;
    short nState[3];
    unsigned char nAiType;
    unsigned char pad0x231;
    short wAiBonus;
    int nCostMult;
    int nCostAdd;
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
    void* unk0xF8;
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


D2SkillStrc* SKILLS_AddSkill(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140248D50
// iblis: differs this unit uses Codex's D2UnitStrc and D2SkillStrc for the same pointers
void SKILLS_RefreshSkill(D2UnitStrc* pUnit, int nSkillId, int nFlags);   // 0x0000000140248460

static inline D2SkillStrc* SKILLS_GetSkillByIdAndOwner(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);
static D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);

static inline D2SkillStrc* SKILLS_GetSkillByIdAndOwner(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (!pUnit->pSkills)
    {
        return 0;
    }

    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
    {
        return 0;
    }

    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
        {
            return pSkill;
        }
        pSkill = pSkill->pNextSkill;
    }
    return 0;
}
static D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    return SKILLS_GetSkillByIdAndOwner(pUnit, nSkillId, nOwnerGUID);
}

// 0x000000014024B4F0
void D2Common_11030(D2UnitStrc* pUnit, int nSkillId, int nLevelBonus)
{
    D2SkillStrc* pSkill = 0;

    if (pUnit)
    {
        pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
        if (!pSkill)
        {
            if (nLevelBonus <= 0)
            {
                return;
            }

            pSkill = SKILLS_AddSkill(pUnit, nSkillId);
            if (!pSkill)
            {
                return;
            }

            D2SkillStrc* pAssigned = SKILLS_GetSkillById(pUnit, nSkillId, -1);
            if (!pAssigned)
            {
                SKILLS_AddSkill(pUnit, nSkillId);
                pAssigned = SKILLS_GetSkillById(pUnit, nSkillId, -1);
            }

            if (pAssigned)
            {
                pAssigned->nSkillLevel = 0;
                SKILLS_RefreshSkill(pUnit, nSkillId, 0);
            }
        }

        if (pSkill->nOwnerGUID == -1)
        {
            pSkill->nLevelBonus = nLevelBonus;
            SKILLS_RefreshSkill(pUnit, nSkillId, 0);
        }
    }
}
