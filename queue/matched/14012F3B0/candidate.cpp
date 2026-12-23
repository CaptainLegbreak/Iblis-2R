#include "D2Assert.h"

typedef unsigned char uint8_t;

struct sub_0000000140098180_State;
struct Item_1401414C0;
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char _unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
    int nTargetType;                       // 0x78
    unsigned int nTargetId;                // 0x7C
};

struct D2MissileDataStrc
{
    char _unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    char _unk0x12[0x2];
    float flCurrentFrame;                   // 0x14
    int nElapsed;                           // 0x18
    char _unk0x1C[0x30 - 0x1C];
    int nData;                              // 0x30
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
    char _unk0x040[0xA8 - 0x40];
    sub_0000000140098180_State* pLight;   // 0x0A8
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
    char _unk0x42[0x15D - 0x42];
    unsigned char nCltParam;                // 0x15D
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
    unsigned char pad0044[0x24];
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

IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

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

struct Tables_14012EA30
{
    char pad[0x1158];
    void* records;
    unsigned long long count;
};
struct D2DataTablesSlotStrc
{
    Tables_14012EA30* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Unit;
struct Unit_14006EC60;
struct Object140128690;

const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nItemsTxtVersion, int nId);   // 0x00000001400DD730
// iblis: differs the same object, seen through the types this unit names
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
bool sub_00000001402D7D50(unsigned char nItemsTxtVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissile, int nSubMissile, D2MissileParamVector* pParams);   // 0x00000001402D7D50
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001401300B0(Object140128690* pMissile, float fDelta);   // 0x00000001401300B0
// iblis: differs the same object, seen through the types this unit names
extern "C" float ceilf(float);   // 0x00000001415A72F8
Item_1401414C0* sub_00000001401414C0(D2UnitStrc* pOwner, int nIndex);   // 0x00000001401414C0
// iblis: differs the same object, seen through the types this unit names
void sub_000000014010D840(void* pKey, D2UnitStrc* pUnit, int bForce);   // 0x000000014010D840
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140098180(sub_0000000140098180_State* pState);   // 0x0000000140098180
void sub_000000014006EEE0(int, int);   // 0x000000014006EEE0
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs 0x140130B20's verified unit passes the unit type as an int here; as a byte the type is zero-extended first
void sub_0000000140130B20(D2UnitStrc* pUnit);   // 0x0000000140130B20
// iblis: differs the same object, seen through the types this unit names

// The body of 0x140130B20, which the link inlined at the first of this function's calls.
inline void MISSILE_CltRemove(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;

    const D2MissilesTxt* pRecord = DATATBLS_GetMissilesTxtRecord(pUnit->nDataSet, pUnit->dwClassId);
    if (pRecord && pRecord->nHook >= 0)
    {
        void* pHook = ((void*)sub_00000001401414C0(pUnit, pRecord->nHook));
        if (pHook)
            sub_000000014010D840(pHook, pUnit, 0);
    }

    sub_0000000140098180_State* pLight = pUnit->pLight;
    pUnit->pLight = 0;
    if (pLight)
        sub_0000000140098180(pLight);

    if (pUnit->dwFlags & 0x200000)
        sub_000000014006EEE0(pUnit->dwUnitId, pUnit->dwUnitType);
    else
        sub_000000014006EE70(pUnit->dwUnitId, pUnit->dwUnitType);
}

inline D2DynamicPathStrc* UnitPath(D2UnitStrc* u)
{
    D2_ASSERT(u);
    D2_ASSERT(u->dwUnitType != 5);
    return u->pDynamicPath;
}

inline int MissileCount(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return static_cast<int>(g_aDataTables[v].pDataTables->count);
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

int sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int a3, int a4);   // 0x000000014026B2A0
// iblis: differs the same object, seen through the types this unit names

inline int* MISSILE_GetDataPtr(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        return &pUnit->pMissileData->nData;
    return nullptr;
}

// Client side of a missile that, when its flag 4 is set, re-aims at its owner every few frames.
// 0x000000014012F3B0
void sub_000000014012F3B0(D2UnitStrc* pMissile, float fDelta)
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
    if (!pMissilesTxtRecord)
    {
        MISSILE_CltRemove(pMissile);
        return;
    }

    int* pData = MISSILE_GetDataPtr(pMissile);
    if (pData && (*pData & 4))
    {
        D2DynamicPathStrc* pPath = pMissile->pDynamicPath;
        if (pPath)
        {
            D2UnitStrc* pOwner = reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(pMissile)));
            if (pOwner)
            {
                unsigned int nStep = pMissilesTxtRecord->nCltParam;
                if (nStep < 1)
                    nStep = 1;
                if (!(Remaining(pMissile) % (int)nStep))
                {
                    pPath->pTargetUnit = pOwner;
                    pPath->nTargetType = pOwner->dwUnitType;
                    pPath->nTargetId = pOwner->dwUnitId;
                    sub_000000014026B2A0(pPath, pMissile, 0, 1);
                }
            }
        }
    }

    SetElapsed(pMissile, Remaining(pMissile));
    sub_00000001401300B0(reinterpret_cast<Object140128690*>(pMissile), fDelta);
}
