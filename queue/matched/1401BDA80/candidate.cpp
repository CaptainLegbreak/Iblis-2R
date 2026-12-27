// Fires the skill's client missile at the unit's target for each of the owner's pets (all, or those of the skill's pet type),
// and then the skill's second missile from the owner.
#include "D2Assert.h"
#include <cstring>

struct StaticPath_1401BDA80
{
    char pad00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
struct DynamicPath_1401BDA80
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct Unit_1401BDA80
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char pad00C[0x38 - 0x0C];
    void* pPath;                            // 0x038
    char pad040[0x124 - 0x40];
    unsigned int flags;                     // 0x124
    char pad128[0x1BD - 0x128];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit_1401BDA80* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit_1401BDA80* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct D2DataTablesStrc
{
    char pad0000[0x1128];
    int nMissiles1128;                      // 0x1128
    char pad112C[0x12E0 - 0x112C];
    int nPetTypes12E0;                      // 0x12E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;                              // 0x04
    int dwUnitId;                           // 0x08
    int dwOwnerId;                          // 0x0C
    char _unk0x10[0x20];
    sub_0000000140C6D100_Link* pNext;       // 0x30
};
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0

struct Record_1401B7560
{
    char aUnk000[0x112];
    char nPetType;                          // 0x112
    char aUnk113[0x2D];
    short wCltMissileA;                   // 0x140
    short wCltMissileB;                  // 0x142
    char aUnk144[0x1A8];
};
struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    Unit_1401BDA80* pOwner;                           // 0x08
    Unit_1401BDA80* pOrigin;                          // 0x10
    Unit_1401BDA80* pTarget;                          // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int aUnk44[21];
};
struct Context_1401BD940
{
    Unit_1401BDA80* pTarget;                          // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    int nSkillLevel;                        // 0x10
    int nSkill;                             // 0x14
    int nMissile;                           // 0x18
};

Unit_1401BDA80* sub_000000014006C8A0(Unit_1401BDA80* pUnit);   // 0x000000014006C8A0
// iblis: differs what it returns is used as a unit here (its type and path are read)
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
void sub_00000001401BD940(Unit_1401BDA80* pOwner, Unit_1401BDA80* pPet, void* pContext);   // 0x00000001401BD940
void sub_00000001400F5CB0(Unit_1401BDA80* pOwner, void (*pfnCallback)(Unit_1401BDA80* pOwner, Unit_1401BDA80* pPet, void* pContext), void* pContext, int nType, bool bGroup);   // 0x00000001400F5CB0
// iblis: differs the units are seen through this file's own view of the struct
void* MISSILE_CreateClientMissile(D2MissileStrc* pMissile, int nUnused);   // 0x0000000140110210

inline unsigned char UNITS_GetVersion(Unit_1401BDA80* pUnit) { return !pUnit ? 0 : pUnit->nItemsTxtVersion; }
inline int UNITS_GetId(Unit_1401BDA80* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int UNITS_GetX(Unit_1401BDA80* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_1401BDA80*)pUnit->pPath)->nX;
    default:
        if (pUnit->pPath)
            return ((DynamicPath_1401BDA80*)pUnit->pPath)->wPosX;
        else
            return 0;
    }
}
inline int UNITS_GetY(Unit_1401BDA80* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_1401BDA80*)pUnit->pPath)->nY;
    default:
        if (pUnit->pPath)
            return ((DynamicPath_1401BDA80*)pUnit->pPath)->wPosY;
        else
            return 0;
    }
}
inline void ForEachPet(Unit_1401BDA80* pOwner, void (*pfnCallback)(Unit_1401BDA80* pOwner, Unit_1401BDA80* pPet, void* pContext), void* pContext)
{
    sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0;
    const int nOwnerId = UNITS_GetId(pOwner);
    while (pLink)
    {
        sub_0000000140C6D100_Link* pNext = pLink->pNext;
        if (pLink->dwOwnerId == nOwnerId)
        {
            Unit_1401BDA80* pPet = CLIENT_FindUnit(pLink->dwUnitId, 1);
            if (pPet)
                pfnCallback(pOwner, pPet, pContext);
        }
        pLink = pNext;
    }
}

// 0x00000001401BDA80
int sub_00000001401BDA80(Unit_1401BDA80* pUnit, int nSkill, int nSkillLevel)
{
    if (pUnit)
        pUnit->flags |= 0x40;
    Unit_1401BDA80* pTarget = sub_000000014006C8A0(pUnit);
    if (!pTarget)
        return 0;
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    Record_1401B7560* pSkill = sub_0000000140067390(nVersion, nSkill);
    if (!pSkill)
        return 0;
    const int nMissile = pSkill->wCltMissileA;
    if (nMissile < 0 || nMissile >= DATATBLS_GetDataTables(nVersion)->nMissiles1128)
        return 0;
    const int nX = UNITS_GetX(pTarget);
    const int nY = UNITS_GetY(pTarget);
    Context_1401BD940 tContext;
    tContext.pTarget = pTarget;
    tContext.nX = nX;
    tContext.nY = nY;
    tContext.nSkillLevel = nSkillLevel;
    tContext.nSkill = nSkill;
    tContext.nMissile = pSkill->wCltMissileA;
    const int nPetType = pSkill->nPetType;
    if (nPetType > 0 && nPetType < DATATBLS_GetDataTables(nVersion)->nPetTypes12E0)
        sub_00000001400F5CB0(pUnit, sub_00000001401BD940, &tContext, nPetType, true);
    else
        ForEachPet(pUnit, sub_00000001401BD940, &tContext);
    const int nMissileA = pSkill->wCltMissileB;
    if (nMissileA >= 0 && nMissileA < DATATBLS_GetDataTables(nVersion)->nMissiles1128)
    {
        D2MissileStrc tMissile;
        memset(&tMissile, 0, sizeof(tMissile));
        tMissile.dwFlags = 1;
        tMissile.pOwner = pUnit;
        tMissile.pOrigin = tContext.pTarget;
        tMissile.nX = tContext.nX;
        tMissile.nY = tContext.nY;
        tMissile.nSkill = tContext.nSkill;
        tMissile.nSkillLevel = tContext.nSkillLevel;
        tMissile.nMissile = nMissileA;
        MISSILE_CreateClientMissile(&tMissile, 0);
    }
    return 1;
}
