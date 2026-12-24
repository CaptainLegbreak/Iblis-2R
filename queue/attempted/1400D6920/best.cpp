// PLAYER_InitClientPlayer
// After Iblis-Codex's PLAYER_InitClientPlayer (1.14d 0x00460BF0, Source/D2Client/UNIT/Player.cpp): gives a new player
// unit on the client its path, inventory, skills, stats, light and facing.
#include <intrin.h>
#include "D2Assert.h"

#pragma intrinsic(_InterlockedExchangeAdd)

struct D2ActiveRoomStrc;
struct Obj_14023DF70;
struct Inventory;
struct D2R01LightStrc;

struct D2DrlgLevelStrc
{
    char _unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2RoomExStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2RoomExStrc* data;                     // 0x18
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x5C];
    int nCollisionPattern;                  // 0x5C
    char _unk0x60[0x80 - 0x60];
    float fDirection;                       // 0x80
    float fNewDirection;                    // 0x84
};

struct D2LightStrc
{
    char _unk0x00[0x18];
    int nSize;                              // 0x18
};

struct Record_14006E750
{
    char _unk0x00[0x4E];
    short nLightRadius;                     // 0x4E
};

struct InventoryView_1400D6920
{
    unsigned int nSignature;                // 0x00
    char _unk0x04[0x4];
    struct D2UnitStrc* pOwner;              // 0x08
    char _unk0x10[0x38];
    int nOwnerId;                           // 0x48
};

void sub_000000014023DFE0(Inventory* self);   // 0x000000014023DFE0
Obj_14023DF70* sub_000000014023DF70();   // 0x000000014023DF70

struct InventoryPtr_1400D6920
{
    Obj_14023DF70* pObject;                 // 0x00

    __forceinline void Reset(Obj_14023DF70* p)
    {
        Obj_14023DF70* pOld = pObject;
        pObject = p;
        if (pOld)
            sub_000000014023DFE0(reinterpret_cast<Inventory*>(pOld));
    }
    __forceinline InventoryView_1400D6920* operator->() const { return reinterpret_cast<InventoryView_1400D6920*>(pObject); }
};

// The control block of a standard shared pointer: a table, then the two counts.
struct RefCount_1400D6920
{
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    virtual void* Slot2() = 0;
    virtual void* Slot3() = 0;
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct WeakPtr_1400D6920
{
    void* pObject;                          // 0x00
    RefCount_1400D6920* pCount;             // 0x08
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    char _unk0x10[0x28 - 0x10];
    unsigned int nLowSeed;                  // 0x28
    unsigned int nHighSeed;                 // 0x2C
    char _unk0x30[0x38 - 0x30];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char _unk0x40[0x90 - 0x40];
    InventoryPtr_1400D6920 tInventory;      // 0x90
    WeakPtr_1400D6920 tInventoryRef;        // 0x98
    D2LightStrc* pLight;                    // 0xA8
    int nStartLight;                        // 0xB0
    char _unk0xB4[0x124 - 0xB4];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nDataSet;                 // 0x1BD
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DE5694;   // 0x0000000141DE5694

void sub_0000000140134940(D2UnitStrc* pUnit);   // 0x0000000140134940
void sub_0000000140224CC0(D2ActiveRoomStrc* pRoom, int nX, int nY, D2UnitStrc* pUnit, int nUnused);   // 0x0000000140224CC0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
void sub_0000000140236CC0(D2UnitStrc* pUnit);   // 0x0000000140236CC0
void sub_0000000140248950(D2UnitStrc* pUnit);   // 0x0000000140248950
void sub_00000001400D6480(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x00000001400D6480
void sub_000000014020DA40(D2UnitStrc* pUnit, void* pUnused, void (*pfnCallback)(D2UnitStrc*, int, int), int nArg);   // 0x000000014020DA40
// iblis: differs the callback is passed as the function it is
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int sub_000000014006C1A0(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0
void sub_0000000140223CB0(D2UnitStrc* pUnit, int nMode);   // 0x0000000140223CB0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140225D80(D2DynamicPathStrc* pPath, int nFlags);   // 0x0000000140225D80
D2UnitStrc* sub_000000014006B290(int nUnitId);   // 0x000000014006B290
Record_14006E750* sub_000000014006E750(unsigned char nVersion, int nClassId);   // 0x000000014006E750
D2LightStrc* sub_0000000140087830(D2UnitStrc* pOwner, int nKind, int nRadius, char nArg3, char nRed, char nGreen, char nBlue);   // 0x0000000140087830
// iblis: differs the same object, seen through the types this unit names
void sub_000000014023A530(D2UnitStrc* pUnit);   // 0x000000014023A530
void sub_00000001400D6320();   // 0x00000001400D6320

__forceinline void UNITS_AllocInventory(D2UnitStrc* pUnit)
{
    RefCount_1400D6920* pCount = pUnit->tInventoryRef.pCount;
    pUnit->tInventoryRef.pObject = nullptr;
    pUnit->tInventoryRef.pCount = nullptr;
    if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
        pCount->Slot3();
    pUnit->tInventory.Reset(sub_000000014023DF70());
    InventoryView_1400D6920* pInventory = pUnit->tInventory.operator->();
    pInventory->pOwner = pUnit;
    pInventory->nOwnerId = pUnit->dwUnitId;
}

inline int DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}

inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    int bInTown = 0;
    if (pRoom && DUNGEON_IsTownLevelId(pRoom->data->pLevel->nLevelId))
        bInTown = 1;
    return bInTown;
}

inline void UNITS_SetFlags(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        pUnit->dwFlags = (pUnit->dwFlags & ~0x20u) | 0xE;
    }
}

inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->dwAnimMode;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void PATH_SetUnitCollisionPattern(D2UnitStrc* pUnit, int nPattern)
{
    UNITS_GetDynamicPath(pUnit)->nCollisionPattern = nPattern;
}

inline void PATH_SetDirection(D2DynamicPathStrc* pPath, int nDirection)
{
    if (pPath)
    {
        const float fDirection = (float)nDirection;
        pPath->fDirection = fDirection;
        pPath->fNewDirection = fDirection;
    }
}

// 0x00000001400D6920
void PLAYER_InitClientPlayer(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    sub_0000000140134940(pUnit);
    sub_0000000140224CC0(pRoom, nX, nY, pUnit, 1);
    if (!sub_0000000140236970(pUnit))
        UNITS_AllocInventory(pUnit);

    sub_0000000140236CC0(pUnit);
    sub_0000000140248950(pUnit);
    sub_000000014020DA40(pUnit, nullptr, sub_00000001400D6480, 0);
    STATLIST_SetUnitStat(pUnit, 0x44, 100, 0);
    STATLIST_SetUnitStat(pUnit, 0x43, 100, 0);
    STATLIST_SetUnitStat(pUnit, 0x45, 100, 0);
    g_0000000141DE5694 = DUNGEON_IsRoomInTown(pRoom);
    sub_000000014006C1A0(pUnit, 5);
    UNITS_SetFlags(pUnit);
    const int nMode = UNITS_GetAnimMode(pUnit);
    if (nMode == 0x11 || nMode == 0)
    {
        sub_0000000140223CB0(pUnit, 1);
        PATH_SetUnitCollisionPattern(pUnit, 5);
        sub_0000000140225D80(UNITS_GetDynamicPath(pUnit), 0x8000);
    }

    const unsigned char nVersion = pUnit->nDataSet;
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    const int nRadius = sub_000000014006E750(nVersion, pUnit->dwClassId)->nLightRadius;
    D2LightStrc* pLight = sub_0000000140087830(pUnit, pPlayer && pUnit != pPlayer, nRadius, 0, (char)0xFF, (char)0xFF, (char)0xFF);
    if (pLight)
    {
        pUnit->pLight = pLight;
        pUnit->nStartLight = pLight->nSize >> 3;
    }

    sub_000000014023A530(pUnit);
    if (pUnit != pPlayer)
    {
        D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
        const unsigned long long lSeed = pUnit->nHighSeed + 0x6AC690C5ull * pUnit->nLowSeed;
        pUnit->nLowSeed = (unsigned int)lSeed;
        pUnit->nHighSeed = (unsigned int)(lSeed >> 32);
        PATH_SetDirection(pPath, (unsigned int)lSeed & 0x3F);
    }

    sub_00000001400D6320();
}
