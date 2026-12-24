#include "D2Assert.h"

typedef unsigned char uint8_t;

struct sub_0000000140087B30_State;
struct Item_14011C0A0;
struct D2DynamicPathStrc
{
    int nPrecisionX;                        // 0x00
    int dwPrecisionY;                        // 0x04
    char _unk0x08[0x80 - 0x08];
    float fUnitSize;                       // 0x80
    float fNewDirection;                    // 0x84
};

struct Snapshot_14010DDE0
{
    int aCurrent[4];                        // 0x00
};

struct Holder_14010DDE0
{
    char pad000[0x448];
    Snapshot_14010DDE0* pSnapshot;          // 0x448
};

struct D2MissileDataStrc
{
    char _unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    char _unk0x12[0x2];
    float flCurrentFrame;                   // 0x14
    int nElapsed;                           // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char _unk0x00C[0x10 - 0x0C];
    D2MissileDataStrc* pMissileData;        // 0x010
    char _unk0x018[0x38 - 0x18];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char _unk0x040[0x78 - 0x40];
    Holder_14010DDE0* p78Holder;                 // 0x078
    char _unk0x080[0xA8 - 0x80];
    sub_0000000140087B30_State* pLight;   // 0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2MissilesTxt
{
    char _unk0x00[0x32];
    short nHook;                            // 0x32
    char _unk0x34[0x40 - 0x34];
    short wCltSubMissile;                   // 0x40
    short wCltSubMissileLast;               // 0x42
    char _unk0x44[0x7C - 0x44];
    int nCltSubLoops;                       // 0x7C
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
    int nLoops;
    unsigned char pad0048[0x20];
    int nCastId;
    unsigned char pad006c[0x2c];
};

struct IAllocator_415AEB00;

struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct D2MissileParamVector
{
    D2MissileStrc* pData;                            // +0x00
    unsigned long long nSize;                        // +0x08
    unsigned long long nCapacity : 63;               // +0x10
    unsigned long long bInline : 1;                  // the top bit: inline storage
    D2MissileStrc aInline[16];                       // +0x18

    __forceinline D2MissileParamVector()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 16;
        bInline = 1;
    }

    __forceinline ~D2MissileParamVector()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct Tables_14010DAF0
{
    char pad[0x1158];
    void* records;
    unsigned long long count;
};
struct D2DataTablesSlotStrc
{
    Tables_14010DAF0* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Unit;
struct Unit_140067500;
struct Object140107760;

const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nItemsTxtVersion, int nId);   // 0x00000001400C5F30
// iblis: differs the same object, seen through the types this unit names
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
bool sub_0000000140290600(unsigned char nItemsTxtVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissile, int nSubMissile, D2MissileParamVector* pParams);   // 0x0000000140290600
void* sub_0000000140110210(D2MissileStrc* pMissile, int nValue);   // 0x0000000140110210
// iblis: differs the same object, seen through the types this unit names
void sub_000000014010EBA0(Object140107760* pMissile, float fDelta);   // 0x000000014010EBA0
// iblis: differs the same object, seen through the types this unit names
extern "C" float ceilf(float);   // 0x0000000141518C38
Item_14011C0A0* sub_000000014011C0A0(D2UnitStrc* pOwner, int nIndex);   // 0x000000014011C0A0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001400EE480(void* pKey, D2UnitStrc* pUnit, int bForce);   // 0x00000001400EE480
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140087B30(sub_0000000140087B30_State* pState);   // 0x0000000140087B30
void sub_0000000140067750(int, int);   // 0x0000000140067750
void sub_0000000140067700(unsigned int dwUnitId, int nUnitType);   // 0x0000000140067700
// iblis: differs 0x14010F610's verified unit passes the unit type as an int here; as a byte the type is zero-extended first
void sub_000000014010F610(D2UnitStrc* pUnit);   // 0x000000014010F610
// iblis: differs the same object, seen through the types this unit names

int sub_0000000140237420(D2UnitStrc* pUnit);   // 0x0000000140237420
// iblis: differs the same object, seen through the types this unit names
int sub_00000001402374A0(D2UnitStrc* pUnit);   // 0x00000001402374A0

inline D2DynamicPathStrc* UnitPath(D2UnitStrc* u)
{
    D2_ASSERT(u);
    D2_ASSERT(u->dwUnitType != 5);
    return u->pDynamicPath;
}

inline float PATH_GetDirection(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return 0.0f;
    return pPath->fUnitSize;
}

inline void PATH_SetDirection(D2DynamicPathStrc* pPath, unsigned char nDirection)
{
    if (!pPath)
        return;
    pPath->fUnitSize = (float)(nDirection & 0x3F);
    pPath->fNewDirection = (float)(nDirection & 0x3F);
}

inline Snapshot_14010DDE0* UNITS_GetSnapshot(D2UnitStrc* u)
{
    Holder_14010DDE0* p78Holder = u->p78Holder;
    if (!p78Holder)
        return nullptr;
    return p78Holder->pSnapshot;
}

inline int UNITS_GetSnapshotFlags(D2UnitStrc* u)
{
    Snapshot_14010DDE0* p = UNITS_GetSnapshot(u);
    if (!p)
        return 0;
    return p->aCurrent[3] & 0xFFFFF800;
}

inline void UNITS_CopySnapshotFlags(D2UnitStrc* u, int nFlags)
{
    Snapshot_14010DDE0* p = UNITS_GetSnapshot(u);
    if (!p)
        return;
    *(long long*)&p->aCurrent[1] = 0;
    p->aCurrent[3] = nFlags;
}

inline D2MissileDataStrc* MissileData(D2UnitStrc* u)
{
    if (!u)
        return nullptr;
    if (u->dwUnitType != 3)
        return nullptr;
    return u->pMissileData;
}

inline void SetElapsed(D2UnitStrc* u, int n)
{
    D2MissileDataStrc* d = MissileData(u);
    if (d)
        d->nElapsed = n;
}

inline int Remaining(D2UnitStrc* u)
{
    if (!u || u->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* d = u->pMissileData;
    if (!d)
        return 0;
    return d->nTotalFrames - (int)ceilf(d->flCurrentFrame / 40.0f);
}

// Client side of a missile that releases a spray of sub-missiles: each takes the parent's direction, position and
// graphics flags, then the parent steps as usual.
// 0x000000014010DDE0
void sub_000000014010DDE0(D2UnitStrc* pMissile, float fDelta)
{
    unsigned char nVersion;
    unsigned nClassId;
    if (!pMissile)
    {
        nVersion = 0;
        nClassId = ~0u;
    }
    else
    {
        nVersion = pMissile->nDataSet;
        nClassId = pMissile->dwClassId;
    }
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nVersion, static_cast<int>(nClassId));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wCltSubMissile < 0)
    {
        sub_000000014010EBA0(reinterpret_cast<Object140107760*>(pMissile), fDelta);
        return;
    }

    const int nMissile = pMissilesTxtRecord->wCltSubMissile;
    const int nLastMissile = pMissilesTxtRecord->wCltSubMissileLast >= 0 ? pMissilesTxtRecord->wCltSubMissileLast : nMissile;
    D2UnitStrc* pOwner = reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pMissile)));
    D2MissileParamVector tParams;
    if (sub_0000000140290600(nVersion, pMissile, pOwner, nMissile, nLastMissile, &tParams))
    {
        D2MissileStrc* const pEnd = tParams.pData + tParams.nSize;
        for (D2MissileStrc* pParam = tParams.pData; pParam != pEnd; ++pParam)
        {
            pParam->nLoops = pMissilesTxtRecord->nCltSubLoops;
            if (D2UnitStrc* pCreated = static_cast<D2UnitStrc*>(sub_0000000140110210(pParam, 0)))
            {
                PATH_SetDirection(UnitPath(pCreated), (unsigned char)PATH_GetDirection(UnitPath(pMissile)));
                const int nX = sub_0000000140237420(pMissile);
                UnitPath(pCreated)->nPrecisionX = nX;
                const int nY = sub_00000001402374A0(pMissile);
                UnitPath(pCreated)->dwPrecisionY = nY;
                const int nFlags = UNITS_GetSnapshotFlags(pMissile);
                Snapshot_14010DDE0* pTarget = UNITS_GetSnapshot(pCreated);
                if (pTarget)
                {
                    pTarget->aCurrent[1] = 0;
                    pTarget->aCurrent[2] = 0;
                    pTarget->aCurrent[3] = nFlags;
                }
            }
            SetElapsed(pMissile, Remaining(pMissile));
        }
    }

    sub_000000014010EBA0(reinterpret_cast<Object140107760*>(pMissile), fDelta);
}
