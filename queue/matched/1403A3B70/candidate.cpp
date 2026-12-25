// iblis: std:c++17
#include "D2Assert.h"
#include <emmintrin.h>
#include <algorithm>

extern "C" float ceilf(float);   // 0x0000000141518C38

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2CoordStrc { int nX, nY; };
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char pad08[8]; D2CoordStrc tPos; };
#define NO_CAST -1
struct D2GameStrc
{
    char pad00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2MissileDataStrc
{
    char pad00[0xC];
    short nSkillId, nSkillLevel;            // 0x0C
    char pad10[0x20];
    int nTargetType;                        // 0x30
    int nTargetId;                          // 0x34
};
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int nMode;
    D2MissileDataStrc* pMissileData;        // 0x10
    char pad18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char pad40[0xA8];
    int nOwnerType, nOwnerId;               // 0xE8
    char padF0[0x38];
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char pad130[0x8D];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_1401B7560
{
    char pad00[0x70];
    unsigned int dwAuraFilter;              // 0x70
    char pad74[0x10];
    unsigned int auraRange;           // 0x84
    char pad88[0x114];
    unsigned int dwCalc4;                   // 0x19C
};
struct Record_1400C5F30
{
    char pad00[0x46];
    short nHitSubMissile;                   // 0x46
    char pad48[0x28];
    int nHitRange;                          // 0x70
    int nHitMaxCount;                       // 0x74
};

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};
struct Tagged14005F1C0;
struct DamageCallbackStorage;
void sub_000000014005EF70(Tagged14005F1C0*);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackStorage(const DamageCallbackStorage& tOther)
    {
        nTaggedObject = 1;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(aInlineData + 0x08), _mm_set_epi64x(0, 0));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(aInlineData + 0x18), _mm_set_epi32(0, 0, 0, 0));
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<DamageCallbackStorage*>(&tOther)));
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageAllocationRef { void* pMemory; };
struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            const DamageAllocationRef tAllocation = { pData };
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tAllocation.pMemory);
        }
    }
};

struct D2DamageStrc
{
    int aHead[16];
    DamageList damageList;
    int aTail[16];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80



void MISSMODE_FillDamageParams(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage);   // 0x0000000140397910



inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}



inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}




inline int GetX(D2CoordStrc t) { return t.nX; }
inline int GetY(D2CoordStrc t) { return t.nY; }
struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
struct Object_1401B5340;
struct Game;
struct Skill;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
bool sub_0000000140361200(Game* pGame, Object_1401B5340* pUnit, Skill* pSkill, int nSkillId, int nLevel);   // 0x0000000140361200
void sub_00000001403974C0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage);   // 0x00000001403974C0
// iblis: differs the damage goes along as a fourth argument, which its body hands on unread
struct D2MissileSpreadContextStrc;
int sub_00000001403A3980(D2MissileSpreadContextStrc* pContext, D2UnitStrc* pUnit);   // 0x00000001403A3980
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, const char* szFile, int nLine);   // 0x00000001403612D0

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}



// A missile whose element byte has both halves set hands the pair to the damage.

#define POS_X nX
#define POS_Y nY
#define POS_ARG GetX(tArgs.tDamage.tTail.tPosition), GetY(tArgs.tDamage.tTail.tPosition)

inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2AuraPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = POS_X;
    tPosition.nY = POS_Y;
    // the callee overwrites the last two arguments before it reads them, and the image stores neither
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, __FILE__, 4743);
}

inline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillId;
}

inline D2MissileDataStrc* MISSILE_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    return pUnit->pMissileData;
}

inline int UNITS_GetType(D2UnitStrc* p) { if (!p) return 6; return p->dwUnitType; }
inline int UNITS_GetTypeB(D2UnitStrc* p) { int n = 6; if (p) n = p->dwUnitType; return n; }
inline D2MissileDataStrc* DataA(D2UnitStrc* p) { D2MissileDataStrc* q = nullptr; if (UNITS_GetTypeB(p) == 3) q = p->pMissileData; return q; }
inline D2MissileDataStrc* DataB(D2UnitStrc* p) { if (p && p->dwUnitType == 3) return p->pMissileData; return nullptr; }
inline unsigned int UNITS_GetTypeC(D2UnitStrc* p) { if (!p) return 6; return p->dwUnitType; }
inline int UNITS_GetTypeD(D2UnitStrc* p) { return p ? p->dwUnitType : 6; }
inline bool IsM1(D2UnitStrc* p) { return UNITS_GetType(p) == 3; }
inline bool IsM2(D2UnitStrc* p) { if (UNITS_GetType(p) != 3) return false; return true; }
inline int IsM3(D2UnitStrc* p) { return UNITS_GetType(p) == 3; }
inline D2MissileDataStrc* DataC(D2UnitStrc* p) { if (UNITS_GetType(p) != 3) return nullptr; return p->pMissileData; }
inline D2MissileDataStrc* DataD(D2UnitStrc* p) { return UNITS_GetType(p) == 3 ? p->pMissileData : nullptr; }
inline int* MISSILE_GetTargetTypePtr(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetType(pUnit) != 3)
        return nullptr;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return &pData->nTargetType;
}
inline int* MISSILE_GetTargetIdPtr(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetType(pUnit) != 3)
        return nullptr;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return &pData->nTargetId;
}
inline int MISSILE_GetTargetType(D2UnitStrc* pUnit)
{
    int* p = MISSILE_GetTargetTypePtr(pUnit);
    if (!p)
        return 6;
    return *p;
}
inline int MISSILE_GetTargetId(D2UnitStrc* pUnit)
{
    int* p = MISSILE_GetTargetIdPtr(pUnit);
    if (!p)
        return 0;
    return *p;
}
inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tPos.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tPos.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct D2MissileSpreadArgsStrc
{
    D2UnitStrc* pOwner;                     // 0x00
    D2UnitStrc* pOrigin;                    // 0x08
    D2UnitStrc* pExclude;                   // 0x10
    int nSkill;                             // 0x18
    int nSkillLevel;                        // 0x1C
    int nCastId;                            // 0x20
    int nMaxCount;                          // 0x24
    int nMissile;                           // 0x28
};

// 0x00000001403A3B70
int sub_00000001403A3B70(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    const Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nVersion, UNITS_GetClassId(pMissile));
    if (!pRecord || pRecord->nHitSubMissile < 0)
        return 1;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 1;

    const int nSkill = MISSILE_GetSkill(pMissile);
    const int nLevel = MISSILE_GetLevel(pMissile);
    Record_1401B7560* pSkill = sub_0000000140067390(pGame->nVersion, nSkill);
    if (!pSkill)
        return 1;

    const int nTargetId = MISSILE_GetTargetId(pMissile);
    const int nTargetType = MISSILE_GetTargetType(pMissile);
    D2UnitStrc* pTarget = sub_000000014032BC80(pGame, nTargetType, nTargetId);
    if (!pTarget)
        return 0;

    const int nX = UNITS_GetX(pMissile);
    const int nY = UNITS_GetY(pMissile);
    int nRange = pRecord->nHitRange;
    if (nRange <= 0)
    {
        nRange = sub_000000014028D240(pGame->nVersion, reinterpret_cast<Object_1401B5340*>(pOwner), pSkill->auraRange, nSkill, nLevel);
        if (nRange < 1)
            nRange = 1;
    }
    int nMaxCount = pRecord->nHitMaxCount;
    if (nMaxCount <= 0)
    {
        nMaxCount = sub_000000014028D240(pGame->nVersion, reinterpret_cast<Object_1401B5340*>(pOwner), pSkill->dwCalc4, nSkill, nLevel);
        if (nMaxCount < 1)
            nMaxCount = 1;
    }

    D2DamageStrc tDamage;
    // the second argument is never read and the link removed it, so its value here is not known
    MISSMODE_FillDamageParams(pGame, nullptr, pMissile, pTarget, &tDamage);
    sub_00000001403974C0(pGame, pMissile, pTarget, &tDamage);

    unsigned int dwFilter = pSkill->dwAuraFilter;
    if (!dwFilter)
        dwFilter = 0xA683;
    D2MissileSpreadArgsStrc tArgs;
    tArgs.pOwner = pOwner;
    tArgs.pOrigin = pMissile;
    tArgs.pExclude = pTarget;
    tArgs.nSkill = nSkill;
    tArgs.nSkillLevel = nLevel;
    tArgs.nCastId = pMissile->dwOwnerGUID;
    tArgs.nMissile = pRecord->nHitSubMissile;
    tArgs.nMaxCount = nMaxCount;
    if (!sub_0000000140361200(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1401B5340*>(pOwner), reinterpret_cast<Skill*>(pSkill), nSkill, nLevel))
    {
        const unsigned int nPrevious = pOwner->dwOwnerGUID;
        pOwner->dwOwnerGUID = pMissile->dwOwnerGUID;
        SKILLS_FindTargetsAtPosition(pGame, pOwner, nX, nY, nRange, dwFilter, reinterpret_cast<AuraCallback>(sub_00000001403A3980), &tArgs, 0);
        pOwner->dwOwnerGUID = nPrevious;
    }
    return 1;
}
