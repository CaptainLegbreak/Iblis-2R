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
    int dwOwnerType;                        // 0x0E8
    int dwOwnerId;                          // 0x0EC
    char unk0xF0[0x38];
    unsigned int dwFlagEx2;                 // 0x128
    int nCastId;                            // 0x12C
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
D2MissilesTxt* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
int sub_00000001403F7EF0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nParam);   // 0x00000001403F7EF0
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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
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
            sub_000000014005F1C0((Tagged14005F1C0*)this);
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
    int nFreezeLength;                      // 0x12C
    int unk0x130;
    int unk0x134[4];
    int nHitClass;                          // 0x144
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
void sub_00000001403EFEE0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage);   // 0x00000001403EFEE0
int sub_00000001403AD930(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, D2DamageStrc* pDamage, int nArg7, const D2OptionalAreaStrc& tArea);   // 0x00000001403AD930

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    unsigned int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->dwFlagEx2 & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->dwOwnerType, pUnit->dwOwnerId);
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
    return pUnit->nCastId;
}

inline void UNITS_SetCastId(D2UnitStrc* pUnit, int nCastId)
{
    if (pUnit)
        pUnit->nCastId = nCastId;
}

// A missile that bursts where it hits: everything in range of its first parameter is frozen for its second.
// 0x00000001403F8020
int MISSMODE_SrvHit_FreezeInArea(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    const D2MissilesTxt* pMissilesTxtRecord = sub_00000001400DD730(pGame->nItemsTxtVersion, UNITS_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 1;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return 1;
    const int nRange = sub_00000001403F7EF0(pGame, pMissile, 0);
    if (nRange <= 0)
        return 1;
    const int nFreezeLength = sub_00000001403F7EF0(pGame, pMissile, 1);
    if (nFreezeLength <= 0)
        return 1;
    const int nX = UNITS_GetXPosition(pMissile);
    const int nY = UNITS_GetYPosition(pMissile);
    D2DamageStrc tDamage = {};
    sub_00000001403EFEE0(pGame, pOwner, pMissile, pUnit, &tDamage);
    tDamage.dwHitFlags |= pMissilesTxtRecord->dwHitFlags;
    tDamage.wResultFlags |= pMissilesTxtRecord->wResultFlags | 1;
    tDamage.nHitClass = 0x60;
    tDamage.nFreezeLength = nFreezeLength;
    const int nPreviousCastId = UNITS_GetCastId(pOwner);
    UNITS_SetCastId(pOwner, UNITS_GetCastId(pMissile));
    sub_00000001403AD930(pGame, pOwner, nX, nY, nRange, &tDamage, 0, D2OptionalAreaStrc());
    UNITS_SetCastId(pOwner, nPreviousCastId);
    return 1;
}
