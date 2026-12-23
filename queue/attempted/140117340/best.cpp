#include "D2Assert.h"

struct Unit;
struct Unit_14006EC60;
struct Unit_14010D840;
struct Object140128690;

struct Flags_140117340
{
    char _unk0x00[0x14];
    unsigned int dwFlags;                   // 0x14
};

struct RoomEx_140117340
{
    char _unk0x00[0x18];
    Flags_140117340* pFlags;                // 0x18
};

struct Room_140117340
{
    char _unk0x00[0x100];
    RoomEx_140117340* pRoomEx;              // 0x100
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x08];
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    char _unk0x10[0x40 - 0x10];
    Room_140117340* pRoom;                  // 0x40
    int n48;                                // 0x48
    int nCollisionType;                     // 0x4C
    char _unk0x50[0xA0 - 0x50];
    int nVelocity;                          // 0xA0
    char _unk0xA4[0xA8 - 0xA4];
    int nAcceleration;                      // 0xA8
};

struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
};

struct D2MissileDataStrc
{
    char _unk0x00[0x14];
    float flCurrentFrame;                   // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char _unk0x008[0x10 - 0x08];
    D2MissileDataStrc* pMissileData;        // 0x010
    char _unk0x018[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char _unk0x040[0x124 - 0x40];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char _unk0x12C[0x1BD - 0x12C];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1400DD730
{
    char _unk0x00[0x1B4];
    unsigned char bCltDestroyOnOwner;       // 0x1B4
    char _unk0x1B5[0x1CC - 0x1B5];
};

extern int g_000000014198C30C;   // 0x000000014198C30C
extern int g_000000014198C308;   // 0x000000014198C308
int sub_000000014008FA70();   // 0x000000014008FA70
int sub_000000014008FDB0();   // 0x000000014008FDB0
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
Unit* sub_000000014006EC60(Unit_14006EC60* pUnit);   // 0x000000014006EC60
bool sub_0000000140130EF0(Unit* pUnit, Unit* pTarget);   // 0x0000000140130EF0
void sub_0000000140131390(Unit_14010D840* pUnit);   // 0x0000000140131390
void sub_00000001401300B0(Object140128690* pMissile, float fDelta);   // 0x00000001401300B0

inline D2DynamicPathStrc* UnitPath(D2UnitStrc* u)
{
    D2_ASSERT(u->dwUnitType != 5);
    return u->pDynamicPath;
}

inline int UNITS_GetTargetX(D2UnitStrc* u)
{
    switch (u->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return u->pStaticPath->nTargetX;
    default:
        return u->pDynamicPath->nTargetX;
    }
}

inline int UNITS_GetTargetY(D2UnitStrc* u)
{
    switch (u->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return u->pStaticPath->nTargetY;
    default:
        return u->pDynamicPath->nTargetY;
    }
}

// Client side of a missile that lives while on screen: once it leaves the view it is removed.
// 0x0000000140117340
void sub_0000000140117340(D2UnitStrc* pMissile, float fDelta)
{
    D2_ASSERT(pMissile);
    if (pMissile->secondaryFlags & 0x8000000)
    {
        pMissile->dwFlagEx |= 0x10000;
        D2DynamicPathStrc* pPath = UnitPath(pMissile);
        if (pPath)
        {
            Room_140117340* pRoom = pPath->pRoom;
            if (!pRoom || !pRoom->pRoomEx || !pRoom->pRoomEx->pFlags || !(pRoom->pRoomEx->pFlags->dwFlags & 0x1000))
            {
                if (pPath->nVelocity)
                {
                    pPath->nCollisionType = 0xF;
                }
                pPath->nVelocity = 0;
                pPath->nAcceleration = 0;
            }
        }
    }

    const int nX = UNITS_GetTargetX(pMissile) - sub_000000014008FA70();
    int bInView = 0;
    if (nX >= 0 && nX <= g_000000014198C30C)
    {
        const int nY = UNITS_GetTargetY(pMissile) - sub_000000014008FDB0();
        if (nY >= 0 && nY <= g_000000014198C308 + 0x40)
        {
            bInView = 1;
        }
    }

    if (bInView)
    {
        if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        {
            pMissile->pMissileData->flCurrentFrame = 5120.0f;
        }
        sub_00000001401300B0(reinterpret_cast<Object140128690*>(pMissile), fDelta);
    }
    else if (pMissile->dwFlagEx & 0x200000)
    {
        Record_1400DD730* pRecord = sub_00000001400DD730(pMissile->nDataSet, pMissile->dwClassId);
        Unit* pOwner = sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(pMissile));
        if (pRecord && (!pRecord->bCltDestroyOnOwner || sub_0000000140130EF0(reinterpret_cast<Unit*>(pMissile), nullptr)))
        {
            sub_0000000140131390(reinterpret_cast<Unit_14010D840*>(pMissile));
        }
    }
}
