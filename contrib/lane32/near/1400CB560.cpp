// Iblis-Codex: GFX_GetUnitCelOffsets (Source/D2Client/ENGINE/Gfx.cpp).
#include "D2Assert.h"

struct D2DynamicPathStrc
{
    char aPad00[0x80];
    float fDirection;                       // 0x80
};
struct Unit
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    char aPad008[4];
    int nMode;                              // 0x00C
    char aPad010[0x28];
    D2DynamicPathStrc* pPath;               // 0x038
    void* pSequence;                        // 0x040
    char aPad048[0x10];
    int nSeqMode;                           // 0x058
    int nSeqFrame;                          // 0x05C
    char aPad060[0x88];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                           // 0x0EC
    char aPad0F0[0x38];
    unsigned int dwFlagsEx;                 // 0x128
    char aPad12C[0x91];
    unsigned char nVersion;                 // 0x1BD
};
struct D2CelStrc
{
    int unk0x00;                            // 0x00
    unsigned int nWidth;                    // 0x04
    unsigned int nHeight;                   // 0x08
    int nOffsetX;                           // 0x0C
    int nOffsetY;                           // 0x10
};
struct Request_1400F55C0
{
    int nKind;                              // 0x00
    int pad04;                              // 0x04
    char b08;                               // 0x08
    bool b09;                               // 0x09
    short pad0A;                            // 0x0A
    int pad0C;                              // 0x0C
    int n10;                                // 0x10
    int pad14;                              // 0x14
    int n18;                                // 0x18
    int pad1C;                              // 0x1C
    void* pad20[3];                         // 0x20
    int nNumber;                            // 0x38
    int pad3C;                              // 0x3C
    void* p40;                              // 0x40
    void* pad48;                            // 0x48
    D2CelStrc* pCel;                        // 0x50
    int nUnit;                              // 0x58
    int pad5C;                              // 0x5C
};
struct Unit2D69D0;
struct Unit_140255BE0;
struct Unit_140236970;
struct Object_1400C5E40;
struct Entry_1400C78A0;
struct sub_00000001400C7820_Unit;
void sub_000000014024CFD0(Unit2D69D0* pUnit, int* pType, int* pClassId, int* pMode);   // 0x000000014024CFD0
int sub_0000000140255BE0(Unit_140255BE0* pUnit, unsigned int nEntry);   // 0x0000000140255BE0
// iblis: differs only the low half of its result is tested here
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
// The second set of tables, which holds the units that the client makes for itself.
inline Unit* GetOtherUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType + 6], nUnitId & 0x7F, nUnitId, nUnitType);
}
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
int sub_000000014028EE00(Unit* pUnit, unsigned int nType, unsigned int nClassId, int nMode, void* pInventory, int* pWeaponClass, unsigned char nVersion);   // 0x000000014028EE00
// iblis: differs its result, the weapon class, is used here
Entry_1400C78A0* sub_00000001400C78A0(Object_1400C5E40* pUnit, int nId, unsigned int nKey);   // 0x00000001400C78A0
Entry_1400C78A0* sub_00000001400C8140(Unit* pUnit, int nId, int nKey);   // 0x00000001400C8140
void* sub_00000001400C7820(sub_00000001400C7820_Unit* pUnit, unsigned int nKey);   // 0x00000001400C7820
int sub_00000001400F3D00(void* p0, Request_1400F55C0* pRequest, void* pResult, int nIndex);   // 0x00000001400F3D00
int sub_0000000140C222E0(Request_1400F55C0* pRequest, void* p1, int n2);   // 0x0000000140C222E0

template<class T> inline T* As(Unit* pUnit) { return reinterpret_cast<T*>(pUnit); }
inline D2DynamicPathStrc* UNITS_GetDynamicPath(Unit* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);
    return pUnit->pPath;
}
inline int UNITS_GetAnimOrSeqMode(Unit* pUnit)
{
    if ((pUnit->nType == 0 || pUnit->nType == 1) && pUnit->pSequence)
        return pUnit->nSeqMode;
    return pUnit->nMode;
}
inline Unit* CUNIT_GetOwnerUnit(Unit* pUnit)
{
    if (!(pUnit->dwFlagsEx & 0x400))
        return nullptr;
    if (pUnit->nOwnerType == 3)
        return GetOtherUnit_140067470(pUnit->nOwnerId, 3);
    return GetUnit_140067470(pUnit->nOwnerId, pUnit->nOwnerType);
}
inline float PATH_GetDirection(D2DynamicPathStrc* pPath) { return pPath ? pPath->fDirection : 0.0f; }
inline int COMPOSIT_GetWeaponClassId(Unit* pUnit, void* pInventory, int nMode)
{
    // The class id's variable also takes the weapon class code, which nobody reads: one stack slot in the original.
    int nClassId = pUnit->nClassId;
    int nType = pUnit->nType;
    if (nMode == -1)
        nMode = UNITS_GetAnimOrSeqMode(pUnit);
    int nUnitMode = nMode;
    if (pUnit->dwFlagsEx & 8)
        sub_000000014024CFD0(As<Unit2D69D0>(pUnit), &nType, &nClassId, &nUnitMode);
    return sub_000000014028EE00(pUnit, nType, nClassId, nMode, pInventory, &nClassId, pUnit->nVersion);
}

inline Unit* CUNIT_GetInventoryOwner(Unit* pUnit)
{
    if (pUnit->dwFlagsEx & 8)
    {
        if (sub_0000000140255BE0(As<Unit_140255BE0>(pUnit), 38))
        {
            Unit* const pOwner = CUNIT_GetOwnerUnit(pUnit);
            if (pOwner)
                return pOwner;
        }
    }
    return pUnit;
}

// Gives the offsets of the cel that a unit's component shows now.
// 0x00000001400CB560
void sub_00000001400CB560(Unit* pUnit, unsigned char bComponent, int* pOffsetX, int* pOffsetY)
{
    D2DynamicPathStrc* const pPath = UNITS_GetDynamicPath(pUnit);
    int nMode;
    {
        int nClassId = pUnit->nClassId;
        int nUnitType = pUnit->nType;
        nMode = UNITS_GetAnimOrSeqMode(pUnit);
        sub_000000014024CFD0(As<Unit2D69D0>(pUnit), &nUnitType, &nClassId, &nMode);
    }

    Unit* const pOwner = CUNIT_GetInventoryOwner(pUnit);
    void* const pInventory = sub_0000000140236970(As<Unit_140236970>(pOwner));

    const int nWeaponClass = COMPOSIT_GetWeaponClassId(pUnit, pInventory, nMode);
    if (!sub_00000001400C78A0(As<Object_1400C5E40>(pUnit), nWeaponClass, 0xFFFFFFFFu) && !sub_00000001400C8140(pUnit, nWeaponClass, -1))
        return;
    if (!sub_00000001400C7820(As<sub_00000001400C7820_Unit>(pUnit), nMode))
        return;

    Request_1400F55C0 tContext = {};
    tContext.nKind = pUnit->nSeqFrame >> 8;
    tContext.nUnit = static_cast<unsigned char>(PATH_GetDirection(pPath));
    // non-original: read through its address, which keeps the parameter in its home slot as in the original
    tContext.b09 = *&reinterpret_cast<const bool&>(bComponent);
    if (sub_00000001400F3D00(pUnit, &tContext, &nMode, -1) && sub_0000000140C222E0(&tContext, nullptr, 1))
    {
        D2_ASSERT(tContext.pCel);
        *pOffsetX = tContext.pCel->nOffsetX;
        *pOffsetY = tContext.pCel->nOffsetY;
    }
}
