#include "D2Assert.h"
#include <new>
#include <cstring>

struct D2UnitStrc;
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2MissileDataStrc { char pad00[0xC]; short nSkillId, nSkillLevel; };
struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };
struct D2StaticPathStrc { char pad00[0x10]; int dwPosX; int dwPosY; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int nMode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
    char pad40[0xA8];
    int nOwnerType, nOwnerId;
    char padF0[0x38];
    unsigned int secondaryFlags;
    int dwOwnerGUID;
};
struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    char pad44[0x24];
    int castId;                 // 0x68
    char pad6C[0x2C];
};
struct Record_1400C5F30 { char pad00[0x46]; short nHitSubMissile; };

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0
void sub_00000001403A1210(D2UnitStrc* pUnit, D2UnitStrc** ppMissiles, unsigned char nCount, D2UnitStrc* pSource, D2UnitStrc* pTarget, unsigned short nSourceArg);   // 0x00000001403A1210
int MISSMODE_SrvHit12_ChainLightning_LightningStrike(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit);   // 0x00000001403A18B0

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct D2MissileInitTable
{
    void* (*pfnDestroy)(void* pThis, unsigned int nFlags);
    void (*pfnInvoke)(void* pThis, D2UnitStrc* const* ppMissile);
};
extern void* g_00000001416465F8[];   // 0x00000001416465F8
struct D2MissileInitCapture { Record_1400C5F30* pRecord; D2UnitStrc* pUnit; };

struct alignas(16) D2MissileInitCallback
{
    union { unsigned char bHeap : 1; unsigned long long nValue; } tTable;
    void* aStorage[0x81];                   // pointers, not bytes: a byte array here moves the callback next to the stack cookie

    D2MissileInitCallback(D2MissileInitCapture tCapture)
    {
        new (aStorage) D2MissileInitCapture(tCapture);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_00000001416465F8);
    }
    ~D2MissileInitCallback()
    {
        void* pObject = Get();
        if (pObject)
        {
            (*static_cast<const D2MissileInitTable* const*>(pObject))->pfnDestroy(pObject, 0);
            sub_000000014005EF70((Tagged14005F1C0*)&tTable);
        }
    }
    void* Get() const
    {
        return tTable.bHeap ? reinterpret_cast<void*>(tTable.nValue & ~1ull) : const_cast<D2MissileInitCallback*>(this);
    }
    bool IsEmpty() const { return Get() == nullptr; }
    void Call(D2UnitStrc* pMissile) const
    {
        void* pObject = Get();
        (*static_cast<const D2MissileInitTable* const*>(pObject))->pfnInvoke(pObject, &pMissile);
    }
    void operator()(D2UnitStrc* const& pMissile) const
    {
        const auto fnEmpty = [&]() { return IsEmpty(); };
        if (!fnEmpty())
            Call(pMissile);
    }
};

// Collects new missiles and hands them to the clients' packet builder eight at a time.
struct D2MissileBatch
{
    D2UnitStrc* pOwner;                     // 0x00
    D2UnitStrc* pSource;                    // 0x08
    D2UnitStrc* pTarget;                    // 0x10
    unsigned short nSourceArg;              // 0x18
    D2UnitStrc* aMissiles[8];               // 0x20
    unsigned int nCount;                    // 0x60

    D2MissileBatch(D2UnitStrc* pUnit, D2UnitStrc* pFrom, D2UnitStrc* pTo, unsigned short nArg)
        : pOwner(pUnit), pSource(pFrom), pTarget(pTo), nSourceArg(nArg), aMissiles{}, nCount(0)
    {
    }
    ~D2MissileBatch()
    {
        Flush();
    }
    void Flush()
    {
        sub_00000001403A1210(pOwner, aMissiles, static_cast<unsigned char>(nCount), pSource, pTarget, nSourceArg);
        nCount = 0;
    }
    void Add(D2UnitStrc* pMissile)
    {
        if (nCount == 8)
        {
            Flush();
            D2MissileBatch* pThis = this;
            const auto fnReset = [&]() { return pThis; };
            fnReset()->nCount = 0;
        }
        aMissiles[nCount++] = pMissile;
    }
};

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosX;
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
        return pUnit->pStaticPath->dwPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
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

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}


// Srvhit handler: spawns the missile's hit sub-missile at the unit it hit (or at the missile), then runs the Chain Lightning one.
// 0x00000001403AAEA0
int sub_00000001403AAEA0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nVersion, UNITS_GetClassId(pMissile));
    if (!pRecord)
        return 1;

    if (pRecord->nHitSubMissile >= 0)
    {
        D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
        D2UnitStrc* pOrigin = pUnit;
        if (!pOrigin)
            pOrigin = pMissile;
        D2MissileBatch tBatch(pOwner, nullptr, nullptr, 0);
        D2MissileStrc tParams = {};
        tParams.dwFlags = 1;
        tParams.pOwner = pOwner;
        tParams.pOrigin = pOrigin;
        tParams.nMissile = pRecord->nHitSubMissile;
        tParams.nX = UNITS_GetX(pOrigin);
        tParams.nY = UNITS_GetY(pOrigin);
        tParams.nSkill = MISSILE_GetSkill(pMissile);
        tParams.nSkillLevel = MISSILE_GetLevel(pMissile);
        tParams.castId = UNITS_GetCastId(pMissile);
        {
            D2MissileInitCallback fnInit(D2MissileInitCapture{ pRecord, pUnit });
            const auto fnSpawn = [&](const D2MissileInitCallback& fn)
            {
                D2UnitStrc* pNewMissile = Create(pGame, &tParams);
                if (pNewMissile)
                {
                    fn(pNewMissile);
                    tBatch.Add(pNewMissile);
                }
            };
            fnSpawn(fnInit);
        }
        tBatch.Flush();
    }
    return MISSMODE_SrvHit12_ChainLightning_LightningStrike(pGame, pMissile, pUnit);
}
