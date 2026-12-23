#include "D2Assert.h"
#include <string.h>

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
    char unk0x90[0x94];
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
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

struct Record_1401B75D0
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

__forceinline unsigned int* STATLIST_GetStateBits(D2StatListStrc* pStatList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30);
}

// The body of 0x000000014029D1C0 for a state that is turned on.
__forceinline void STATES_ToggleStateOn(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(UNITS_GetItemsTxtVersion(pUnit))->nStatesTxtRecordCount)
        return;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned int nMask = 1u << (nState & 31);
        const unsigned int nOld = STATLIST_GetStateBits(pStatList)[nIndex];
        STATLIST_GetStateBits(pStatList)[nIndex] = nMask | nOld;
        if (!(nOld & nMask))
        {
            const unsigned char nVersion = pUnit->nItemsTxtVersion;
            const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
            STATLIST_GetStateBits(pStatList)[nOffset + nIndex] |= nMask;
            Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
                pUnit->secondaryFlags |= 8;
        }
    }
    sub_00000001402AA2B0(pUnit);
}

struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nDifficulty;              // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
struct Record_14006CAE0
{
    char unk0x000[0x1BA];
    signed char nColdEffect[3];             // 0x1BA
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0

struct D2DamageStrc;
struct DamageCallbackStorage;
struct DamageAllocator;

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged); // 0x000000014005F1C0
void Damage_1403991D0(D2DamageStrc* pDestination, const D2DamageStrc* pSource); // 0x00000001403991D0
// iblis: differs the copy constructor, called as a function on this unit's own view of the damage
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct D2AuraCallbackStrc;
int sub_000000014047E0D0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit); // 0x000000014047E0D0
void sub_000000014047EE30(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, D2DamageStrc* pDamage); // 0x000000014047EE30
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage); // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage); // 0x000000014039A0C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    unsigned __int64 nTaggedObject;
    char aInlineData[0x20];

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

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct DamageList
{
    void* pData;
    unsigned __int64 nSize;
    __int64 nCapacity;

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    char aDamage[0x40];
    DamageList damageList;
    char aOtherFields[0x100];
    DamageCallbackStorage callback;
};

struct AuraArgs
{
    int nField00;                                    // +0x00
    int nSkillId;                                    // +0x04
    int nSkillLevel;                                 // +0x08
    int nLength;                                     // +0x0C
    int nState;                                      // +0x10
    int aStat[6];                                    // +0x14
    int aValue[6];                                   // +0x2C
    char unk0x44[0x8];                               // +0x44
    int bApplyState;                                 // +0x4C
    D2DamageStrc* pDamage;                           // +0x50
};

// what the state callback gets: fourteen stats with their values
struct StateArgs
{
    int nField00;                                    // +0x00
    int nSkillId;                                    // +0x04
    int nSkillLevel;                                 // +0x08
    int nLength;                                     // +0x0C
    int nState;                                      // +0x10
    int aStat[14];                                   // +0x14
    int aValue[14];                                  // +0x4C
    char unk0x84[0x1C];                              // +0x84
};

struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    void* pReserved;                                 // +0x10
    void* pArgs;                                     // +0x18
};

inline void SKILLS_ApplyAuraState(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, AuraArgs* pArgs)
{
    StateArgs tArgs;
    memset(&tArgs, 0, sizeof(tArgs));
    tArgs.nField00 = pArgs->nField00;
    tArgs.nSkillId = pArgs->nSkillId;
    tArgs.nSkillLevel = pArgs->nSkillLevel;
    tArgs.nLength = pArgs->nLength;
    tArgs.nState = pArgs->nState;
    for (int i = 0; i < 6; ++i)
    {
        tArgs.aStat[i] = pArgs->aStat[i];
        tArgs.aValue[i] = pArgs->aValue[i];
    }
    D2AuraCallbackStrc tCallback;
    tCallback.pArgs = &tArgs;
    tCallback.pOwner = pOwner;
    tCallback.pGame = pGame;
    sub_000000014047E0D0(&tCallback, pUnit);
}

struct D2ColdTargetStrc
{
    D2UnitStrc* pUnit;
    unsigned char nDifficulty;
};

inline bool MONSTERS_CanBeChilled(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nDifficulty)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return true;
    Record_14006CAE0* pMonStatsTxt = sub_000000014006CAE0(pGame->nItemsTxtVersion, pUnit->dwClassId);
    return pMonStatsTxt && pMonStatsTxt->nColdEffect[nDifficulty] < 0;
}

inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100;
}

// Area callback of a cold skill: puts the state on the target when the skill has one, hits it when the skill has damage and freezes one in
// five; monsters that cold can't slow are left alone.
// 0x00000001404826B0
int sub_00000001404826B0(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit)
{
    D2GameStrc* pGame = pAuraCallback->pGame;
    D2UnitStrc* pOwner = pAuraCallback->pOwner;
    AuraArgs* pArgs = (AuraArgs*)pAuraCallback->pArgs;
    const D2ColdTargetStrc tTarget = { pUnit, sub_0000000140377340(pGame, pOwner).nDifficulty };
    if (!MONSTERS_CanBeChilled(pGame, tTarget.pUnit, tTarget.nDifficulty))
        return 0;
    if (pArgs->bApplyState)
        SKILLS_ApplyAuraState(pGame, pOwner, pUnit, pArgs);
    if (pArgs->pDamage)
    {
        D2DamageStrc damage;
        Damage_1403991D0(&damage, pArgs->pDamage);
        sub_000000014047EE30(pGame, pOwner, pUnit, pArgs->nSkillId, pArgs->nSkillLevel, &damage);
        SUNITDMG_ExecuteEvents(pGame, pOwner, pUnit, 1, &damage);
        SUNITDMG_ExecuteMissileDamage(pGame, pOwner, pUnit, &damage);
    }
    if (AI_RollPercentage(pUnit) < 20)
        STATES_ToggleStateOn(pUnit, 107);
    else
        sub_000000014029D1C0(pUnit, 107, 0);
    return 1;
}
