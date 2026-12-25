#include <new>

struct D2MissileDataStrc { char pad00[0x3C]; int nCollisionKind; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int mode;                               // 0x0C
    D2MissileDataStrc* pMissileData;        // 0x10
    char pad18[0xD0];
    int nOwnerType, nOwnerId;               // 0xE8
    char padF0[0x38];
    unsigned int secondaryFlags;            // 0x128
};
struct D2GameStrc;
typedef int (*D2UnitFindCallback)(D2UnitStrc* pUnit, void* pArg);
struct D2MissileCollisionModeStrc
{
    D2UnitFindCallback pfUnitFindCallback;
    int nCollisionMask;
};
extern D2MissileCollisionModeStrc g_00000001418AA270[];   // 0x00000001418AA270
extern void* const g_0000000141646528[];   // 0x0000000141646528

struct D2MissileHitCapture
{
    D2GameStrc* pGame;
    int nMode;
    D2UnitStrc* pOwner;
};
struct D2MissileHitCallback
{
    union { unsigned char bHeap : 1; unsigned long long nValue; } tTable;
    void* aStorage[4];

    D2MissileHitCallback(D2MissileHitCapture tCapture)
    {
        new (aStorage) D2MissileHitCapture(tCapture);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_0000000141646528);
    }
    D2MissileHitCallback(const D2MissileHitCallback& tOther);
    ~D2MissileHitCallback() {}
};

int sub_0000000140399200(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140399200
int sub_00000001403AA060(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403AA060
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
bool sub_0000000140290D20(D2UnitStrc* pMissile, int nCollisionMask, D2MissileHitCallback tCallback, D2UnitStrc* pOwner);   // 0x0000000140290D20

inline bool MISSILE_CheckCollisionKind(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return false;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return false;
    return pData->nCollisionKind == 1;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline int UNITS_GetMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline int Pick4(bool b, int& n) { if (b) n = 1; return n; }
inline int Step(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    if (MISSILE_CheckCollisionKind(pMissile))
        return sub_0000000140399200(pGame, pMissile);
    return sub_00000001403AA060(pGame, pMissile);
}

// 0x00000001403AC0C0
int sub_00000001403AC0C0(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    int nResult = Step(pGame, pMissile);
    const int nMode = UNITS_GetMode(pMissile);
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const D2MissileHitCapture tCapture = { pGame, nMode, pOwner };
    const int nMask = g_00000001418AA270[nMode].nCollisionMask;
    const bool bHit = sub_0000000140290D20(pMissile, nMask, tCapture, pOwner);
    return Pick4(bHit, nResult);
}
