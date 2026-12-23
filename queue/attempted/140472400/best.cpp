#include "D2Assert.h"

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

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
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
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
    unsigned long long nCapacity;           // 0x10: the top bit for the memory inside
    char aInline[0xC0];                     // 0x18

    __forceinline DamageList() : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0), nCapacity(0x8000000000000010ull) {}

    __forceinline ~DamageList()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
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
    char unk0x107[0x65];
    int nSkillUseCounter;                   // 0x16C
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
    char unk0x70[0x60];
    D2StatListStrc* pLastList;              // 0xD0
    D2StatListStrc* pMyLastList;            // 0xD8
};
struct AiCommand
{
    AiCommand* pNextCommand;                // 0x00
    char unk0x08[0x8];
    int nCommand;                           // 0x10
    int nParam[4];                          // 0x14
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
    char unk0x24[0x4];
    unsigned char nField28;                 // 0x28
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
    char unk0x10[0x4];
    int nFlags;                             // 0x14
    char unk0x18[0xC];
    int nParam1;                            // 0x24
    int nParam2;                            // 0x28
    int nParam3;                            // 0x2C
    unsigned int nParam4;                   // 0x30
    char unk0x34[0x4];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nFlags4C;                           // 0x4C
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
    char unk0x40[0xC];
    int nFrame;                             // 0x04C
    int nLastFrame;                         // 0x050
    char unk0x54[0x10];
    int nFrameSpeed;                        // 0x064
    char unk0x68[0x20];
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

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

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

inline bool SUNIT_IsAlive(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    if (pUnit->dwFlagEx & 0x10000)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
        if (pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 17)
            return false;
        return true;
    case 1:
        if (pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12)
            return false;
        return true;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return false;
        return true;
    }
}

struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct UnitEvent
{
    unsigned char nType;                    // 0x00
    char unk0x01[0x3];
    int nExpireFrame;                       // 0x04
    char unk0x08[0x30];
    UnitEvent* pNextUnitEvent;              // 0x38
};
struct Record_1401B7560
{
    char unk0x00[0x29];
    unsigned char bAlwaysHit : 1;           // 0x29
    char unk0x2A[0x15C];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    int nHitClass;                          // 0x18C
    int aCalcs[4];                          // 0x190
    char unk0x1A0[0xAD];
    unsigned char nSrcDam;                  // 0x24D
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
void sub_0000000140379390(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140379390
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
struct Unit;
int sub_0000000140471AB0(Unit* pUnit);   // 0x0000000140471AB0
bool sub_0000000140280BD0(Unit* pUnit);   // 0x0000000140280BD0
void sub_0000000140471C80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nSkillId, int nParam1, int nParam2);   // 0x0000000140471C80
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct D2RoomPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);
void sub_00000001403ACFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RoomPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, int nUnused9, int nUnused10);   // 0x00000001403ACFE0
struct Context_1403AE280;
struct Item_1403AE280;
int sub_00000001403AE280(Context_1403AE280* pContext, Item_1403AE280* pUnit);   // 0x00000001403AE280
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
unsigned short SUNITDMG_GetResultFlags(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
void SUNITDMG_AllocCombat(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
bool Drain(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, bool bKnockback);   // 0x000000014039B150
struct Damage_1403B5C20;
int sub_00000001403B5C20(Unit* pUnit, Damage_1403B5C20* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20

// Keeps the nearest id above the last one, and the smallest one for when there is none above.
struct D2NextTargetStrc
{
    D2UnitStrc* pNext;                      // 0x00
    unsigned int nNextId;                   // 0x08
    D2UnitStrc* pFirst;                     // 0x10
    unsigned int nFirstId;                  // 0x18
    unsigned int nLastId;                   // 0x1C
    unsigned int nSeen;                     // 0x20

    D2NextTargetStrc(unsigned int nLast) : pNext(nullptr), nNextId(0xFFFFFFFF), pFirst(nullptr), nFirstId(nLast), nLastId(nLast), nSeen(0) {}
};

inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2RoomPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the last two arguments aren't stored by the image and their value isn't known
    sub_00000001403ACFE0(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, 0, 0);
}

// Finds the next target around the unit after the last one.
inline D2UnitStrc* SKILLS_FindNextTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, int nRange, unsigned int dwFilter, unsigned int nLast)
{
    D2NextTargetStrc tNext(nLast);
    SKILLS_FindTargetsAtPosition(pGame, pUnit, 0, 0, nRange, dwFilter, reinterpret_cast<int(*)(D2AuraCallbackStrc*, D2UnitStrc*)>(sub_00000001403AE280), &tNext, 0);
    D2UnitStrc* pTarget = tNext.pNext;
    if (!pTarget)
        pTarget = tNext.pFirst;
    tNext.pNext = pTarget;
    return pTarget;
}

// The frame of the unit's first event of a type.
inline int EVENT_GetEventFrame(D2UnitStrc* pUnit, int nType)
{
    int nFrame = 0;
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->nType == nType && pEvent->nExpireFrame > 0 && (pEvent->nExpireFrame < nFrame || nFrame == 0))
            nFrame = pEvent->nExpireFrame;
    }
    return nFrame;
}

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->nType == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

// One hit of the skill on a target.
__forceinline void SKILLS_Strike(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, Record_1401B7560* pSkillsTxt, int nSkillId, int nSkillLevel)
{
    D2DamageStrc tDamage = {};
    const bool bAlwaysHit = pSkillsTxt->bAlwaysHit;
    tDamage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), bAlwaysHit, 0);
    if (tDamage.wResultFlags & 1)
    {
        tDamage.wResultFlags |= pSkillsTxt->wResultFlags;
        tDamage.dwHitFlags |= pSkillsTxt->dwHitFlags;
        if (pSkillsTxt->nHitClass)
            tDamage.aOtherFields[11] = pSkillsTxt->nHitClass;
        tDamage.aDamage[5] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[0], nSkillId, nSkillLevel);
        sub_00000001403B5C20(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_1403B5C20*>(&tDamage), nSkillId, nSkillLevel);
    }
    unsigned char nSrcDam = pSkillsTxt->nSrcDam;
    if (!nSrcDam)
        nSrcDam = 0x80;
    SUNITDMG_AllocCombat(pGame, pUnit, pTarget, &tDamage, nSrcDam);
    Drain(pGame, pUnit, pTarget, 0, true);
}

// How often the skill strikes now.
inline int SKILLS_GetStrikeCount(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (pUnit->dwUnitType == 1)
    {
        if (static_cast<unsigned int>(SEED_RollRandomNumber(&pUnit->pSeed)) & 1)
            return 0;
        return 1;
    }
    if (sub_0000000140377340(pGame, pUnit).nSecond == 1)
        return 1;
    if (pGame->dwGameFrame < pSkill->nParam3)
        return 0;
    pSkill->nParam3 = sub_0000000140471AB0(reinterpret_cast<Unit*>(pUnit)) + pGame->dwGameFrame;
    return sub_0000000140280BD0(reinterpret_cast<Unit*>(pUnit)) ? 2 : 1;
}

// Holds the attack in its frame and strikes the units around one after the other, once for each weapon in the weapon's own time.
// 0x0000000140472400
int sub_0000000140472400(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId);
    if (!pSkill)
        return 0;
    const int nParam1 = pSkill->nParam1;
    const int nParam2 = pSkill->nParam2;
    if (!nParam1 || !nParam2)
    {
        sub_0000000140471C80(pGame, pUnit, pSkill, nSkillId, nParam1, nParam2);
        return 0;
    }
    const int nSkillFlags = pSkill->nFlags;
    const int nPhase = nSkillFlags & 3;
    if (!(nSkillFlags & 1))
        return 0;
    if (!SUNIT_IsAlive(pUnit))
        return 0;
    if (nPhase != 3)
    {
        if (pUnit->dwUnitType == 0)
        {
            if (EVENT_GetEventFrame(pUnit, 1) - pGame->dwGameFrame <= 1)
            {
                sub_0000000140379390(pGame, pUnit, 3);
            }
            else
            {
                EVENT_DeleteEvent(pGame, pUnit, 0);
                Event(pGame, pUnit, 0, pGame->dwGameFrame + 1, nullptr, 1, 0, 0);
            }
        }
        else
        {
            pUnit->nFrame &= 0xFF;
            pUnit->nLastFrame = pUnit->nFrame;
            pUnit->nFrameSpeed = 0x400;
        }
    }
    int nStrikes = SKILLS_GetStrikeCount(pGame, pUnit, pSkill);
    {
        D2SkillStrc* const pFirstSkill = pSkill;
        for (int i = 0; i < nStrikes; ++i)
        {
            D2UnitStrc* pTarget = SKILLS_FindNextTarget(pGame, pUnit, 5, 0xA783, pFirstSkill->nParam4);
            if (!pTarget)
            {
                pFirstSkill->nParam4 = 0xFFFFFFFF;
                nStrikes = 0;
            }
            else
            {
                pFirstSkill->nParam4 = pTarget->dwUnitId;
                SKILLS_Strike(pGame, pUnit, pTarget, pSkillsTxt, nSkillId, nSkillLevel);
            }
            pSkill = SKILLS_GetHighestLevelSkill(pUnit, nSkillId);
            if (!pSkill)
            {
                if (nPhase == 3)
                    sub_0000000140471C80(pGame, pUnit, nullptr, nSkillId, nParam1, nParam2);
                return 0;
            }
            if (pSkill->nFlags & 0x2000)
                pSkill->nFlags &= ~0x2000;
            else
                pSkill->nFlags |= 0x2000;
        }
    }
    if (nPhase == 3)
        sub_0000000140471C80(pGame, pUnit, pSkill, nSkillId, nParam1, nParam2);
    return 1;
}
