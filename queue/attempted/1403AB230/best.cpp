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
    char pad00[0x46];
    short nHitSubMissile[2];                // 0x46
    char pad4A[0x12];
    int dwParam[5];                         // 0x5C
    char pad70[0x34];
    unsigned int dwCountCalc;               // 0xA4
    char padA8[0x120];
    unsigned int dwChainRangeCalc;               // 0x1C8
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0
void sub_00000001403A1210(D2UnitStrc* pUnit, D2UnitStrc** ppMissiles, unsigned char nCount, D2UnitStrc* pSource, D2UnitStrc* pTarget, unsigned short nSourceArg);   // 0x00000001403A1210
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x000000014028D750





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
extern void* g_0000000141646598[];   // 0x0000000141646598
extern void* g_0000000141646658[];   // 0x0000000141646658
struct D2MissileInitCapture { D2UnitStrc* pHitUnit; bool bFlag; D2UnitStrc* pTarget; };
struct D2MissileChainCapture { D2UnitStrc* pHitUnit; bool bFlag; D2UnitStrc* pTarget; int* pCount; };

struct alignas(16) D2MissileInitCallback
{
    union { unsigned char bHeap : 1; unsigned long long nValue; } tTable;
    void* aStorage[0x81];                   // pointers, not bytes: a byte array here moves the callback next to the stack cookie

    D2MissileInitCallback(D2MissileInitCapture tCapture)
    {
        new (aStorage) D2MissileInitCapture(tCapture);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_0000000141646598);
    }
    D2MissileInitCallback(D2MissileChainCapture tCapture)
    {
        new (aStorage) D2MissileChainCapture(tCapture);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_0000000141646658);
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

inline int MISSILE_EvalCalc(D2GameStrc* pGame, D2UnitStrc* pMissile, int nCalc)
{
    const int nLevel = MISSILE_GetLevel(pMissile);
    const int nMissileId = UNITS_GetClassId(pMissile);
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    return MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwner, nCalc, nMissileId, nLevel);
}

inline int MISSILE_EvalCalcR(D2GameStrc* pGame, D2UnitStrc* pMissile, const unsigned int* pCalc)
{
    const int nLevel = MISSILE_GetLevel(pMissile);
    const int nMissileId = UNITS_GetClassId(pMissile);
    const int nCalc = *pCalc;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    return MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwner, nCalc, nMissileId, nLevel);
}

struct D2UnitListStrc
{
    D2UnitStrc** ppUnits;                   // 0x00
    long long nUnits;                       // 0x08
    D2UnitStrc** begin() const { return ppUnits; }
    D2UnitStrc** end() const { return ppUnits + nUnits; }
};
D2UnitListStrc* sub_0000000140362E60(D2GameStrc* pGame, D2UnitStrc* pUnit, int nRange, int nX, int nY);   // 0x0000000140362E60
// iblis: differs its definition names the unit list by a placeholder record; the loop here needs the array and count at the front
void sub_0000000140362F70(D2GameStrc* pGame, D2UnitListStrc* pList);   // 0x0000000140362F70
// iblis: differs same unit list, freed here; its definition names the list by a placeholder record
int sub_000000014032E420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x000000014032E420

// 0x00000001403AB230
int sub_00000001403AB230(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, int nArg)
{
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nVersion, UNITS_GetClassId(pMissile));
    if (!pRecord || pRecord->nHitSubMissile[0] < 0)
        return 1;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    D2UnitStrc* pOrigin = pUnit;
    if (!pUnit)
        pOrigin = pMissile;
    const bool bFlag = pRecord->dwParam[0] > 0;
    D2MissileBatch tBatch(pOwner, nullptr, nullptr, 0);
    D2MissileStrc tParams = {};
    tParams.dwFlags = 1;
    tParams.pOwner = pOwner;
    tParams.pOrigin = pOrigin;
    tParams.nMissile = pRecord->nHitSubMissile[0];
    tParams.nX = UNITS_GetX(pOrigin);
    tParams.nY = UNITS_GetY(pOrigin);
    tParams.nSkill = MISSILE_GetSkill(pMissile);
    tParams.nSkillLevel = MISSILE_GetLevel(pMissile);
    tParams.castId = UNITS_GetCastId(pMissile);
    tParams.pTarget = pOrigin;

    const auto fnSpawn = [&](const D2MissileInitCallback& fn)
    {
        D2UnitStrc* pNewMissile = Create(pGame, &tParams);
        if (pNewMissile)
        {
            fn(pNewMissile);
            tBatch.Add(pNewMissile);
        }
    };
    fnSpawn(D2MissileInitCallback(D2MissileInitCapture{ pUnit, bFlag, pOrigin }));

    const int nLevelM = MISSILE_GetLevel(pMissile);
    const int nMissileIdM = UNITS_GetClassId(pMissile);
    const int nCalcM = pRecord->dwCountCalc;
    D2UnitStrc* pOwnerM = SUNIT_GetOwner(pGame, pMissile);
    const int nMaxCount = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwnerM, nCalcM, nMissileIdM, nLevelM);
    if (nMaxCount > 0)
    {
        const int nFromMissile = pRecord->dwParam[1];
        const int nLevelR = MISSILE_GetLevel(pMissile);
        const int nMissileIdR = UNITS_GetClassId(pMissile);
        const int nCalcR = pRecord->dwChainRangeCalc;
        D2UnitStrc* pOwnerR = SUNIT_GetOwner(pGame, pMissile);
        const int nRange = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwnerR, nCalcR, nMissileIdR, nLevelR);
        tParams.nMissile = pRecord->nHitSubMissile[1] >= 0 ? pRecord->nHitSubMissile[1] : pRecord->nHitSubMissile[0];

        D2UnitListStrc* const pList = sub_0000000140362E60(pGame, pMissile, nRange, UNITS_GetX(pMissile), UNITS_GetY(pMissile));
        if (pList)
        {
            int nCount = 0;
            D2UnitStrc** ppEnd = pList->ppUnits + pList->nUnits;
            for (D2UnitStrc** ppUnit = pList->ppUnits; ppUnit != ppEnd; ++ppUnit)
            {
                if (*ppUnit == pUnit || !sub_000000014032E420(pGame, pOwner, *ppUnit, true))
                    continue;

                if (nFromMissile > 0)
                {
                    tParams.nX = UNITS_GetX(pMissile);
                    tParams.nY = UNITS_GetY(pMissile);
                    tParams.nTargetX = UNITS_GetX(*ppUnit);
                    tParams.nTargetY = UNITS_GetY(*ppUnit);
                    tParams.pTarget = *ppUnit;
                    tParams.dwFlags |= 0x20;
                }
                else
                {
                    tParams.nX = UNITS_GetX(*ppUnit);
                    tParams.nY = UNITS_GetY(*ppUnit);
                }
                tParams.pTarget = *ppUnit;

                fnSpawn(D2MissileInitCallback(D2MissileChainCapture{ pUnit, bFlag, *ppUnit, &nCount }));
                if (nCount >= nMaxCount)
                    break;
            }
            sub_0000000140362F70(nullptr, pList);   // first argument dropped by the link
        }
    }
    tBatch.Flush();
    return 3;
}
