// iblis: std:c++17
// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0xA8];
    int nOwnerType;                        // 0x0E8
    int nOwnerId;                          // 0x0EC
    char unk0xF0[0x38];
    unsigned int secondaryFlags;                 // 0x128
    int dwOwnerGUID;                            // 0x12C
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2MissilesTxt
{
    char unk0x00[0xD0];
    unsigned int dwHitFlags;                // 0xD0
    unsigned short wResultFlags;            // 0xD4
};
D2MissilesTxt* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
int sub_000000014039F940(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam);   // 0x000000014039F940
// iblis: differs the same object, seen through the types this unit names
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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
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
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList[14];
    DamageList damageList;
    int unk0x118[5];
    int nCalculatedEffect;                      // 0x12C
    int unk0x130;
    int unk0x134[4];
    int nEffectParam;                          // 0x144
    int unk0x148[2];
    int unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");
struct D2OptionalAreaStrc
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10
    bool bHasValue;                         // 0x18

    D2OptionalAreaStrc() : bHasValue(false) {}
};
void MISSMODE_FillDamageParams(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x0000000140397910
int SKILLS_ApplyAreaDamage(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, D2DamageStrc* pDamage, int nArg7, const D2OptionalAreaStrc& tArea);   // 0x0000000140361C20
// iblis: differs the same object, seen through the types this unit names

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (pUnit == nullptr)
        return 0xFFFFFFFF;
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

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline void UNITS_SetCastId(D2UnitStrc* pUnit, int dwOwnerGUID)
{
    if (pUnit)
        pUnit->dwOwnerGUID = dwOwnerGUID;
}

// A missile that bursts where it hits: everything in range of its first parameter is frozen for its second.
// 0x000000014039FA70
int MISSMODE_SrvHit_FreezeInArea(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    const D2MissilesTxt* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nItemsTxtVersion, UNITS_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 1;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 1;
    const int nRange = sub_000000014039F940(pGame, pMissile, 0);
    if (nRange <= 0)
        return 1;
    const int nCalculatedEffect = sub_000000014039F940(pGame, pMissile, 1);
    if (nCalculatedEffect <= 0)
        return 1;
    const int nX = UNITS_GetXPosition(pMissile);
    const int nY = UNITS_GetYPosition(pMissile);
    D2DamageStrc tDamage = {};
    MISSMODE_FillDamageParams(pGame, pOwner, pMissile, pUnit, &tDamage);
    tDamage.dwHitFlags |= pMissilesTxtRecord->dwHitFlags;
    tDamage.wResultFlags |= pMissilesTxtRecord->wResultFlags | 1;
    tDamage.nEffectParam = 0x60;
    tDamage.nCalculatedEffect = nCalculatedEffect;
    const int nPreviousCastId = UNITS_GetCastId(pOwner);
    UNITS_SetCastId(pOwner, UNITS_GetCastId(pMissile));
    SKILLS_ApplyAreaDamage(pGame, pOwner, nX, nY, nRange, &tDamage, 0, D2OptionalAreaStrc());
    UNITS_SetCastId(pOwner, nPreviousCastId);
    return 1;
}
