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
struct D2MissileHitWhere { int nX, nY; unsigned char nKind; };
struct D2MissileHitSpec
{
    D2MissileHitWhere tWhere;               // 0x00
    unsigned char nRange;                   // 0x0C
    unsigned char nFlags;                   // 0x0D
    unsigned short nCollisionMask;          // 0x0E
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
    char pad6C[4];
    int nInitFunc;              // 0x70
    int nInitArg;               // 0x74
    char pad78[0xC];
    D2MissileHitSpec tHitSpec;  // 0x84
    char pad94[4];
};
struct Record_1400C5F30
{
    char pad00[0x3A];
    short nSubMissile;                      // 0x3A
    char pad3C[0x20];
    int dwParam[5];                         // 0x5C
    char pad70[0x34];
    unsigned int dwSrvCalc;                 // 0xA4
    char padA8[0x103];
    unsigned char nCollideType;             // 0x1AB
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0
void sub_00000001403A1210(D2UnitStrc* pUnit, D2UnitStrc** ppMissiles, unsigned char nCount, D2UnitStrc* pSource, D2UnitStrc* pTarget, unsigned short nSourceArg);   // 0x00000001403A1210
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x000000014028D750
D2UnitStrc* sub_00000001403AA5F0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nKind);   // 0x00000001403AA5F0
D2MissileHitWhere* sub_0000000140293F20(D2MissileHitWhere* pWhere, D2UnitStrc* pUnit, bool bCoords);   // 0x0000000140293F20
D2UnitStrc* sub_0000000140397440(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140397440
int sub_0000000140236BE0(D2UnitStrc* pUnit);   // 0x0000000140236BE0
int sub_0000000140236C40(D2UnitStrc* pUnit);   // 0x0000000140236C40
struct D2DataTablesStrc { char pad00[0x1128]; int nMissilesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
typedef int (*D2UnitFindCallback)(D2UnitStrc* pUnit, void* pArg);
struct D2MissileCollisionModeStrc
{
    D2UnitFindCallback pfUnitFindCallback;
    int nCollisionMask;
};
extern D2MissileCollisionModeStrc g_00000001418AA270[];   // 0x00000001418AA270

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct D2MissileInitTable
{
    void* (*pfnDestroy)(void* pThis, unsigned int nFlags);
    void (*pfnInvoke)(void* pThis, D2UnitStrc* const* ppMissile);
};
extern void* g_0000000141646558[];   // 0x0000000141646558
struct D2MissileInitCapture { D2UnitStrc* pMissile; D2UnitStrc* pTarget; D2UnitStrc* pOwner; };

struct alignas(16) D2MissileInitCallback
{
    union { unsigned char bHeap : 1; unsigned long long nValue; } tTable;
    void* aStorage[0x81];                   // pointers, not bytes: a byte array here moves the callback next to the stack cookie

    D2MissileInitCallback(D2MissileInitCapture tCapture)
    {
        new (aStorage) D2MissileInitCapture(tCapture);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_0000000141646558);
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

__forceinline int UNITS_GetX(D2UnitStrc* pUnit)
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

__forceinline int UNITS_GetY(D2UnitStrc* pUnit)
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

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned int UNITS_GetCastId(D2UnitStrc* pUnit)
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

inline bool DATATBLS_IsMissile(D2GameStrc* pGame, int nMissile)
{
    if (nMissile < 0)
        return false;
    const unsigned char nVersion = pGame->nVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return nMissile < g_aDataTables[nVersion].pDataTables->nMissilesTxtRecordCount;
}

struct D2MissileAimMode { unsigned char nKind = 0; bool bCoords = false; };

struct D2MissileAimParams { D2MissileAimMode tMode; int nSweep; int nInitArg; };

inline D2MissileAimMode MISSILE_GetAimMode(const Record_1400C5F30* pRecord)
{
    if (static_cast<unsigned int>(pRecord->dwParam[0]) <= 7)
        return D2MissileAimMode{ static_cast<unsigned char>(pRecord->dwParam[0]), pRecord->dwParam[1] > 0 };
    return D2MissileAimMode{};
}

inline D2MissileAimParams MISSILE_GetAimParams(const Record_1400C5F30* pRecord)
{
    D2MissileAimParams tParams;
    tParams.tMode = MISSILE_GetAimMode(pRecord);
    tParams.nSweep = pRecord->dwParam[2];
    tParams.nInitArg = pRecord->dwParam[3];
    return tParams;
}

inline D2MissileHitSpec MakeSpec(const D2MissileHitWhere& tWhere, unsigned char nRange, unsigned char nFlags)
{
    D2MissileHitSpec tSpec;
    tSpec.tWhere = tWhere;
    tSpec.nRange = nRange;
    tSpec.nCollisionMask = 0;
    tSpec.nFlags = nFlags;
    return tSpec;
}
// 0x00000001403AA890
int sub_00000001403AA890(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nVersion, UNITS_GetClassId(pMissile));
    if (!pRecord)
        return 2;

    const int nSubMissile = pRecord->nSubMissile;
    if (!DATATBLS_IsMissile(pGame, nSubMissile))
        return 2;

    const D2MissileAimParams tAim = MISSILE_GetAimParams(pRecord);
    const int nLevel = MISSILE_GetLevel(pMissile);
    const int nMissileId = UNITS_GetClassId(pMissile);
    const int nCalc = pRecord->dwSrvCalc;
    D2UnitStrc* pMissileOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nRange = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pMissileOwner, nCalc, nMissileId, nLevel);

    D2UnitStrc* pHit = sub_00000001403AA5F0(pGame, pMissile, tAim.tMode.nKind);
    if (!pHit)
        return 2;

    long long aWhere[2];                    // room for the callee's D2MissileHitWhere, eight-byte aligned
    D2MissileHitSpec tSpec = MakeSpec(*sub_0000000140293F20(reinterpret_cast<D2MissileHitWhere*>(aWhere), pHit, tAim.tMode.bCoords), static_cast<unsigned char>(nRange), tAim.nSweep ? 2 : 0);
    if (!tSpec.tWhere.nKind)
        return 2;
    tSpec.nCollisionMask = static_cast<unsigned short>(g_00000001418AA270[pRecord->nCollideType].nCollisionMask);

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nSkillId = MISSILE_GetSkill(pMissile);
    const int nSkillLevel = MISSILE_GetLevel(pMissile);
    const int nCastId = UNITS_GetCastId(pMissile);
    D2UnitStrc* pTarget = sub_0000000140397440(pGame, pMissile);

    D2MissileStrc tParams = {};
    tParams.dwFlags = 1;
    tParams.pOwner = pOwner;
    tParams.nMissile = nSubMissile;
    tParams.nX = UNITS_GetX(pMissile);
    tParams.nY = UNITS_GetY(pMissile);
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.castId = nCastId;
    tParams.tHitSpec = tSpec;
    if (pTarget)
    {
        tParams.nTargetX = UNITS_GetX(pTarget);
        tParams.nTargetY = UNITS_GetY(pTarget);
    }
    else
    {
        tParams.nTargetX = sub_0000000140236BE0(pMissile);
        tParams.nTargetY = sub_0000000140236C40(pMissile);
    }
    if (tParams.nTargetX || tParams.nTargetY)
        tParams.dwFlags |= 0x20;
    if (tAim.nInitArg > 0)
    {
        tParams.dwFlags |= 0x400;
        tParams.nInitArg = 1;
        tParams.nInitFunc = 9;
    }

    D2MissileBatch tBatch(pOwner, pTarget, nullptr, 0);
    {
        D2MissileInitCallback fnInit(D2MissileInitCapture{ pMissile, pTarget, pOwner });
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
    return 2;
}
