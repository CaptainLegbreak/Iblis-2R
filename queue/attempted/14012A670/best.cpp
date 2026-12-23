// iblis: std:c++17
#include <cstring>


static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2MissileDataStrc
{
    char _unk0x00[0x0C];
    short nSkill;                           // 0x0C
    short nLevel;                           // 0x0E
    char _unk0x10[0x14 - 0x10];
    float fRange;                           // 0x14
    char _unk0x18[0x30 - 0x18];
    int nTargetX;                           // 0x30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2MissileDataStrc* pMissileData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x12C - 0x40];
    int dwOwnerGUID;                        // 0x12C
};

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char _unk0x48[0x14];                    // 0x48
    int nRange;                             // 0x5C
    char _unk0x60[0x08];                    // 0x60
    int nCastId;                            // 0x68
    char _unk0x6C[0x04];                    // 0x6C
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x20];                    // 0x78
};

extern "C" float __cdecl ceilf(float fValue);   // 0x00000001415A72F8
D2UnitStrc* sub_000000014006E4F0(int nUnitId, int nUnitType);   // 0x000000014006E4F0
D2UnitStrc* sub_000000014006EC60(D2UnitStrc* pUnit);   // 0x000000014006EC60
void* sub_00000001401316E0(D2MissileStrc* pMissile, int nValue);   // 0x00000001401316E0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->wPosX;
        }
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            for (int nOnce = 1; nOnce; --nOnce) {}
            return pUnit->pDynamicPath->wPosY;
        }
        return 0;
    }
}

inline int MISSILE_GetSkill(D2UnitStrc* pMissile)
{
    if (!pMissile || pMissile->dwUnitType != UNIT_MISSILE)
    {
        return 0;
    }
    if (!pMissile->pMissileData)
    {
        return 0;
    }
            for (unsigned int nOnce = 1; nOnce; --nOnce) {}
    return pMissile->pMissileData->nSkill;
}

inline int MISSILE_GetLevel(D2UnitStrc* pMissile)
{
    if (!pMissile || pMissile->dwUnitType != UNIT_MISSILE)
    {
        return 0;
    }
    if (!pMissile->pMissileData)
    {
        return 0;
    }
    return pMissile->pMissileData->nLevel;
}

inline int MISSILE_GetRange(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE && pMissile->pMissileData)
    {
        return static_cast<int>(ceilf(pMissile->pMissileData->fRange / 40.0f));
    }
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
    return 0;
}

inline int* MISSILE_GetTargetXPointer(D2UnitStrc* pMissile)
{
    if (pMissile && pMissile->dwUnitType == UNIT_MISSILE)
    {
        if (D2MissileDataStrc* pMissileData = pMissile->pMissileData)
        {
            for (int nOnce = 1; nOnce; --nOnce) {}
            return &pMissileData->nTargetX;
        }
        else
        {
            return nullptr;
        }
            VanishingLoop(1);
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
    }
    return nullptr;
}

inline int MISSILE_GetTargetX(D2UnitStrc* pMissile)
{
    int* c_o_pTargetX = MISSILE_GetTargetXPointer(pMissile); int* o_pTargetX = c_o_pTargetX;
    int*& pTargetX = o_pTargetX;
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
    if (pTargetX)
    {
        return *pTargetX;
    }
    return 0;
}

inline void MISSILE_SetTargetX(D2UnitStrc* pMissile, int nTargetX)
{
    struct W_pTargetX_1 { int* v; }; W_pTargetX_1 w_pTargetX; w_pTargetX.v = MISSILE_GetTargetXPointer(pMissile);
            VanishingLoop(1);
    if (w_pTargetX.v)
    {
        *w_pTargetX.v = nTargetX;
    }
            for (int nOnce = 1; nOnce; --nOnce) {}
}

// Where a link missile ends without a hit: throws the next one from it to the missile it is linked with.
// After Iblis-Codex's MISSILE_CltHitLinkMissile.
// 0x000000014012A670
int MISSILE_CltHitLinkMissile(D2UnitStrc* pMissile, D2UnitStrc* pHitUnit)
{ D2UnitStrc* c_pHitUnit = pHitUnit; D2UnitStrc*& l_pHitUnit = c_pHitUnit; D2UnitStrc* c_pMissile = pMissile; D2UnitStrc*& l_pMissile = c_pMissile;
    if (l_pHitUnit)
    {
        return 0;
    }

    struct W_pLinked_2 { D2UnitStrc* v; }; W_pLinked_2 w_pLinked; w_pLinked.v = sub_000000014006E4F0(MISSILE_GetTargetX(l_pMissile), 3);
    D2UnitStrc*& pTarget = w_pLinked.v;
            for (int nOnce = 1; nOnce; --nOnce) {}
    if (pTarget)
    {
            for (int nNone = 0; 0 > nNone; ++nNone) {}
        D2MissileStrc tMissile;
        memset(&tMissile, 0, sizeof(tMissile));
        tMissile.dwFlags = 0xA021;
        tMissile.pOwner = sub_000000014006EC60(l_pMissile);
        tMissile.nMissile = 0x160;
        tMissile.nSkill = MISSILE_GetSkill(l_pMissile);
            for (long long nNone = 0; nNone < 0; ++nNone) {}
        tMissile.nSkillLevel = MISSILE_GetLevel(l_pMissile);
        tMissile.nCastId = l_pMissile->dwOwnerGUID;
        tMissile.nRange = MISSILE_GetRange(pTarget);
        tMissile.nX = UNITS_GetXPosition(l_pMissile);
        tMissile.nY = UNITS_GetYPosition(l_pMissile);
        tMissile.nTargetX = UNITS_GetXPosition(pTarget);
            VanishingLoop(1);
        tMissile.nTargetY = UNITS_GetYPosition(pTarget);
        D2UnitStrc* c_pNew = static_cast<D2UnitStrc*>(sub_00000001401316E0(ArgValue_E(&tMissile), 0)); D2UnitStrc* pNew = c_pNew;
        if (pNew)
        {
            { auto t_8026 = pTarget->dwUnitId; MISSILE_SetTargetX(pNew, t_8026); }
        }
    }

    return 1;
}
