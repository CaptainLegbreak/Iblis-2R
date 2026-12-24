#include "D2Assert.h"

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];    // 0x00
        unsigned long long nTaggedObject;   // 0x00
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* getObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (DamageCallbackObject* pObject = getObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();                 // 0x00
    void (*pfFree)(DamageAllocator*, void*); // 0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;   // 0x00
};

struct DamageListEntry { int aWords[3]; };

struct DamageList
{
    DamageListEntry* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0xC0];                     // 0x18

    __forceinline DamageList() : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
    unsigned short wExtra;                  // 0x06
    int aDamage[14];                        // 0x08
    DamageList damageList;                  // 0x40
    int aOtherFields[16];                   // 0x118
    DamageCallbackStorage callback;         // 0x158
};

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    char unk0x24[0x44];
    D2StatListStrc* pNextList;              // 0x68
    char unk0x70[0x20];
    D2StatListStrc* first;              // 0x90
    D2StatListStrc* second;            // 0x98
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2SkillIdStrc
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillIdStrc* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x30];
    int nSkillLevel;                        // 0x40
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x4C
    char unk0x48[0x4];
    int nFlags4C;                           // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;                // 0x298
    char unk0x2D4[0xF94];
    int nRecords_1268;               // 0x1230
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct Unit;
struct GamePrefix;
struct Damage_140369EF0;
struct Record_1401B7560
{
    char unk0x00[0x29];
    unsigned char nFlags29;                 // 0x29
    char unk0x2A[0x44];
    short wTgtOverlay;                         // 0x6E
    char unk0x70[0x30];
    short nState;                           // 0xA0
    short nAuraState;                       // 0xA2
    char unk0xA4[0xEC];
    int aCalcs[4];                          // 0x190
    char unk0x1A0[0xAD];
    unsigned char nSrcDam;                  // 0x24D
    char unk0x24E[0x36];
    unsigned char nElement;                 // 0x284
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
D2UnitStrc* SKILLS_FindLeapAttackTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140428BC0
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024BD10
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x00000001403507F0
int sub_000000014023CB60(D2UnitStrc* pUnit);   // 0x000000014023CB60
int sub_0000000140369EF0(Unit* pUnit, Damage_140369EF0* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140369EF0
struct Game;
struct Damage;
void SUNITDMG_AllocCombat(Game* pGame, Unit* pAttacker, Unit* pDefender, Damage* pDamage, unsigned char nSrcDam);   // 0x0000000140350A70
bool sub_0000000140429270(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState, int nSkillId, int nSkillLevel);   // 0x0000000140429270
bool Drain(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, bool bKnockback);   // 0x000000014034FC30
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x000000014023A360
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
struct List;
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x000000014020D610

inline D2SkillStrc* SKILLS_GetHighestLevelSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nFlags4C == 0)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
    }
    return pBest;
}

inline D2StatListStrc* STATLIST_GetStateList(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pList = pStatList->first; pList; pList = pList->pNextList)
    {
        if (pList->nState == nState)
            return pList;
    }
    for (D2StatListStrc* pList = pStatList->second; pList; pList = pList->pNextList)
    {
        if (pList->nState == nState)
            return pList;
    }
    return nullptr;
}

inline void SKILLS_ApplyHitState(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return;
    if (pSkillsTxt->nAuraState >= 0 && pSkillsTxt->nAuraState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount && (pDamage->wResultFlags & 1))
    {
        if (sub_0000000140429270(pGame, pTarget, pSkillsTxt->nAuraState, nSkillId, nSkillLevel))
            return;
    }
    if (pSkillsTxt->nState > 0 && pSkillsTxt->nState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        sub_0000000140429270(pGame, pUnit, pSkillsTxt->nState, nSkillId, nSkillLevel);
}

// Strikes the skill's target, and on a hit gives it the skill's state, or else the attacker, and ends the state 21 on the target.
// 0x0000000140429410
int sub_0000000140429410(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId);
    if (!pSkill)
        return 0;
    D2UnitStrc* pTarget = SKILLS_FindLeapAttackTarget(pGame, pUnit, pSkill);
    if (!pTarget)
        return 0;
    D2DamageStrc tDamage = {};
    const bool bAlwaysHit = pSkillsTxt->nFlags29 & 1;
    const int nToHit = SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel);
    tDamage.wResultFlags = SUNITDMG_GetResultFlags(reinterpret_cast<GamePrefix*>(pGame), pUnit, pTarget, nToHit, bAlwaysHit, 0);
    if (tDamage.wResultFlags & 1)
    {
        tDamage.wResultFlags |= 8;
        tDamage.aOtherFields[11] = sub_000000014023CB60(pUnit);
        tDamage.dwHitFlags |= 0x20;
        tDamage.aDamage[5] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[0], nSkillId, nSkillLevel);
        if (pSkillsTxt->nElement > 0)
        {
            tDamage.aOtherFields[13] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[3], nSkillId, nSkillLevel);
            if (tDamage.aOtherFields[13] > 0)
                reinterpret_cast<unsigned char*>(&tDamage.aOtherFields[12])[1] = pSkillsTxt->nElement;
        }
        sub_0000000140369EF0(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_140369EF0*>(&tDamage), nSkillId, nSkillLevel);
        unsigned char nSrcDam = pSkillsTxt->nSrcDam;
        if (!nSrcDam)
            nSrcDam = 128;
        SUNITDMG_AllocCombat(reinterpret_cast<Game*>(reinterpret_cast<GamePrefix*>(pGame)), reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Unit*>(pTarget), reinterpret_cast<Damage*>(&tDamage), nSrcDam);
        SKILLS_ApplyHitState(pGame, pUnit, pTarget, nSkillId, nSkillLevel, &tDamage);
        Drain(reinterpret_cast<D2GameStrc*>(reinterpret_cast<GamePrefix*>(pGame)), pUnit, pTarget, 0, true);
        if (pSkillsTxt->wTgtOverlay > 0 && pSkillsTxt->wTgtOverlay <= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nRecords_1268)
            UNITS_SetOverlay(pTarget, pSkillsTxt->wTgtOverlay);
        if (D2StatListStrc* pList = STATLIST_GetStateList(pTarget, 21))
        {
            sub_000000014020D2B0(pTarget->nItemsTxtVersion, pList);
            if (pList->dwFlags >= 0)
                STATLIST_FreeStatList(pGame->nItemsTxtVersion, reinterpret_cast<List*>(pList));
        }
    }
    return 1;
}
