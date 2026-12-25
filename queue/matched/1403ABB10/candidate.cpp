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
struct D2GameStrc
{
    char pad00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2MissileDataStrc
{
    char pad00[0xC];
    short nSkillId, nSkillLevel;            // 0x0C
    short nTotalFrames;                     // 0x10
    char pad12[2];
    float flCurrentFrame;                   // 0x14
    char pad18[4];
    unsigned int dwHitState;                  // 0x1C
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
struct Record_1400C5F30
{
    char pad00[0x5C];
    int dwParam[5];                         // 0x5C
    char pad70[0x48];
    unsigned char nFlags;                // 0xB8
    char padB9[0x17];
    unsigned int dwHitFlags;                // 0xD0
    unsigned short wResultFlags;            // 0xD4
    char padD6[0xF2];
    unsigned int dwAuraRangeCalc;           // 0x1C8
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

struct D2DamageHeadStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList[14];
};
struct D2DamageTailStrc
{
    int aFieldsBeforeAmount[7];
    int nAmount;
    int nField138;
    D2CoordStrc tPosition;                  // 0x13C
    int nEffectParam;                       // 0x144
    bool bHitClassActiveSet;                // 0x148
    int aLaterFields[3];
};
struct D2DamageStrc : D2DamageHeadStrc
{
    DamageList damageList;
    D2DamageTailStrc tTail;
    DamageCallbackStorage callback;
    __forceinline D2DamageStrc() : D2DamageHeadStrc{}, tTail{} {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80



void MISSMODE_FillDamageParams(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage);   // 0x0000000140397910



inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (pUnit == nullptr) return ~0u; return pUnit->dwClassId;
}

inline int GetId2(D2UnitStrc* p) { if (!p) return -1; return p->dwClassId; }
inline int GetId3(D2UnitStrc* p) { return p ? p->dwClassId : -1; }
inline unsigned int GetId4(D2UnitStrc* p) { if (p) return p->dwClassId; return -1; }
inline unsigned int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline void UNITS_SetCastId(D2UnitStrc* pUnit, unsigned int nCastId)
{
    if (pUnit)
        pUnit->dwOwnerGUID = nCastId;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if ((pUnit->secondaryFlags & 0x400) == 0)
        return nullptr;
    D2UnitStrc* p = sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
    return p;
}

inline unsigned int MISSILE_GetFlags(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->dwHitState;
}

inline void MISSILE_SetFlags(D2UnitStrc* pUnit, unsigned int dwFlags)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return;
    pData->dwHitState = dwFlags;
}

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->flCurrentFrame / 40.0f);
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
int sub_0000000140399200(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140399200
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x000000014028D750
int sub_00000001403ABA30(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x00000001403ABA30
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, const char* pUnused9, int nUnused10);   // 0x00000001403612D0

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

inline int MISSILE_GetElapsedFrames(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    const int nFrames = (int)ceilf(pData->flCurrentFrame / 40.0f);
    return pData->nTotalFrames - nFrames;
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tPos;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = pUnit->pDynamicPath->wPosX;
            pCoord->nY = pUnit->pDynamicPath->wPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

// A missile whose element byte has both halves set hands the pair to the damage.
inline void MISSILE_SetDamageElements(D2UnitStrc* pMissile, D2DamageStrc* pDamage)
{
    if (!pMissile || pMissile->dwUnitType != 3)
        return;
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pMissile->nVersion, pMissile->dwClassId);
    if (!pRecord)
        return;
    const int nFlags = pRecord->nFlags;
    const bool bHigh = (nFlags & 0xF0) != 0;
    const bool bLow = (nFlags & 0xF) != 0;
    if (bHigh & bLow)
    {
        pDamage->tTail.nEffectParam = nFlags;
        pDamage->tTail.bHitClassActiveSet = true;
    }
}


inline void SKILLS_FindTargetsAtPosition(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2AuraPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the callee overwrites the last two arguments before it reads them, and the image stores neither
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, nullptr, 0);
}

struct D2MissileHitArgsStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pAttacker;                  // 0x08
    D2DamageStrc tDamage;                   // 0x10
};

// 0x00000001403ABB10
int sub_00000001403ABB10(D2GameStrc* pGame, D2UnitStrc* pMissile0)
{
    D2UnitStrc* const& pMissile = pMissile0;
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nVersion, UNITS_GetClassId(pMissile));
    if (!pRecord)
        return 2;

    const int nPeriod = std::max(pRecord->dwParam[0], 1);
    if (MISSILE_GetElapsedFrames(pMissile) % nPeriod)
        return sub_0000000140399200(pGame, pMissile);

    const int nLevel = MISSILE_GetLevel(pMissile);
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    unsigned int nMissileId = -1;
    if (pMissile)
        nMissileId = pMissile->dwClassId;
    const int nRange = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwner, pRecord->dwAuraRangeCalc, nMissileId, nLevel);
    if (nRange <= 0)
        return sub_0000000140399200(pGame, pMissile);

    D2MissileHitArgsStrc tArgs = { pGame, pOwner };
    // the second argument is never read and the link removed it, so its value here is not known
    MISSMODE_FillDamageParams(pGame, nullptr, pMissile, nullptr, &tArgs.tDamage);
    tArgs.tDamage.dwHitFlags |= pRecord->dwHitFlags;
    tArgs.tDamage.wResultFlags |= pRecord->wResultFlags;
    if (MISSILE_GetFlags(pMissile) & 4)
        tArgs.tDamage.wResultFlags &= ~0x40;
    else
        MISSILE_SetFlags(pMissile, MISSILE_GetFlags(pMissile) | 4);
    MISSILE_SetDamageElements(pMissile, &tArgs.tDamage);
    if (tArgs.tDamage.wResultFlags & 0x40)
        UNITS_GetCoords(pMissile, &tArgs.tDamage.tTail.tPosition);

    const unsigned int nPrevious = UNITS_GetCastId(pOwner);
    UNITS_SetCastId(pOwner, UNITS_GetCastId(pMissile));
    SKILLS_FindTargetsAtPosition(pGame, pMissile, GetX(tArgs.tDamage.tTail.tPosition), GetY(tArgs.tDamage.tTail.tPosition), nRange, 0xA783, sub_00000001403ABA30, &tArgs, 0);
    UNITS_SetCastId(pOwner, nPrevious);
    return sub_0000000140399200(pGame, pMissile);
}
