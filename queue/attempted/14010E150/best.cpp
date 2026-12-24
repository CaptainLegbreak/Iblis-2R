#include "D2Assert.h"

typedef unsigned char uint8_t;

struct sub_0000000140087B30_State;
struct Item_14011C0A0;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2MissileDataStrc
{
    char _unk0x00[0x0C];
    short nSkill;                           // 0x0C
    short nSkillLevel;                      // 0x0E
    short nTotalFrames;                     // 0x10
    char _unk0x12[0x2];
    float flCurrentFrame;                   // 0x14
    int nElapsed;                           // 0x18
    unsigned int dwFlags;                   // 0x1C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char _unk0x00C[0x10 - 0x0C];
    D2MissileDataStrc* pMissileData;        // 0x010
    char _unk0x018[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char _unk0x040[0xA8 - 0x40];
    sub_0000000140087B30_State* pLight;   // 0x0A8
    char _unk0x0B0[0x124 - 0xB0];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x12C - 0x128];
    int dwOwnerGUID;                        // 0x12C
    char _unk0x130[0x1BD - 0x130];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2MissilesTxt
{
    char _unk0x00[0x32];
    short nHook;                            // 0x32
    char _unk0x34[0x40 - 0x34];
    short wCltSubMissile;                   // 0x40
    char _unk0x42[0x1A8 - 0x42];
    unsigned char nCltSubLoops;             // 0x1A8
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
bool sub_0000000140290070(unsigned char nItemsTxtVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissile, int nSubMissile, D2MissileParamVector* pParams);   // 0x0000000140290070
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

inline unsigned int MISSILE_GetFlags(D2UnitStrc* u)
{
    if (!u || u->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* d = u->pMissileData;
    if (!d)
        return 0;
    return d->dwFlags;
}

inline void MISSILE_SetFlags(D2UnitStrc* u, unsigned int dwFlags)
{
    if (u && u->dwUnitType == 3 && u->pMissileData)
        u->pMissileData->dwFlags = dwFlags;
}

inline int MISSILE_GetSkill(D2UnitStrc* u)
{
    if (!u || u->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* d = u->pMissileData;
    if (!d)
        return 0;
    return d->nSkill;
}

inline int MISSILE_GetLevel(D2UnitStrc* u)
{
    if (!u || u->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* d = u->pMissileData;
    if (!d)
        return 0;
    return d->nSkillLevel;
}

inline int UNITS_GetOwnerGUID(D2UnitStrc* u)
{
    if (!u)
        return -1;
    return u->dwOwnerGUID;
}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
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

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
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

// Client side of a missile that releases its sub-missile once, then marks itself (flag 4) so it does not again.
// 0x000000014010E150
void sub_000000014010E150(D2UnitStrc* pMissile, float fDelta)
{
    unsigned char nVersion;
    int nClassId;
    if (!pMissile)
    {
        nVersion = 0;
        nClassId = -1;
    }
    else
    {
        nVersion = pMissile->nDataSet;
        nClassId = pMissile->dwClassId;
    }
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(nVersion, static_cast<int>(nClassId));
    if (pMissilesTxtRecord && pMissilesTxtRecord->wCltSubMissile >= 0 && !(MISSILE_GetFlags(pMissile) & 4))
    {
        D2UnitStrc* pOwner = reinterpret_cast<D2UnitStrc*>(sub_0000000140067500(reinterpret_cast<Unit_140067500*>(pMissile)));
        const int nMissile = pMissilesTxtRecord->wCltSubMissile;
        const int nSkill = MISSILE_GetSkill(pMissile);
        const int nLevel = MISSILE_GetLevel(pMissile);
        const int nCastId = UNITS_GetOwnerGUID(pMissile);
        const int nLoops = pMissilesTxtRecord->nCltSubLoops;
        D2MissileStrc tParams = {};
        tParams.dwFlags = 1;
        if (nLoops)
        {
            tParams.dwFlags = 9;
            tParams.nLoops = nLoops;
        }
        tParams.pOwner = pOwner;
        tParams.nMissile = nMissile;
        tParams.nX = UNITS_GetXPosition(pMissile);
        tParams.nY = UNITS_GetYPosition(pMissile);
        tParams.nSkill = nSkill;
        tParams.nSkillLevel = nLevel;
        tParams.nCastId = nCastId;
        if (sub_0000000140110210(&tParams, 0))
        {
            MISSILE_SetFlags(pMissile, MISSILE_GetFlags(pMissile) | 4);
        }
    }

    sub_000000014010EBA0(reinterpret_cast<Object140107760*>(pMissile), fDelta);
}
