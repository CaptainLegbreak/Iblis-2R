#include "D2Assert.h"

struct D2UnitStrc;
struct Object_1401B5340;

struct Path
{
    unsigned short nFracX;                  // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nFracY;                  // 0x04
    unsigned short nY;                      // 0x06
    char aUnknown08[8];
    int staticX;                            // 0x10
    int staticY;                            // 0x14
};

struct Unit
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int nUnitId;                            // 0x08
    int nMode;                              // 0x0C
    void* pData;                            // 0x10
    char aUnknown18[0x20];
    Path* path;                             // 0x38
    char aUnknown40[0xE4];
    unsigned int flags;                     // 0x124
    char aUnknown128[0x95];
    unsigned char nVersion;                 // 0x1BD
};

struct Record_1401B7560
{
    char aUnknown000[0x140];
    short wCltMissileA;                        // 0x140
    short wCltMissileB;                        // 0x142
    char aUnknown144[0x4C];
    int nCalc1;                             // 0x190
    int dwCalc2;                             // 0x194
};

struct D2MissileStrc
{
    unsigned int dwFlags;                    // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfx;                               // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    unsigned int n48;                       // 0x48
    unsigned int n4C;                       // 0x4C
    int nFrame;                             // 0x50
    int nActivateFrame;                     // 0x54
    int nAttack;                            // 0x58
    int nRange;                             // 0x5C
    int nLight;                             // 0x60
    char aUnknown64[4];
    int n68;                                // 0x68
    char aUnknown6C[4];
    int n70;                                // 0x70
    int n74;                                // 0x74
    char aUnknown78[0x20];
};
static_assert(sizeof(D2MissileStrc) == 0x98, "the descriptor's size");

struct D2DataTablesStrc
{
    char aUnknown0000[0x1128];
    int nMissilesTxtRecordCount;            // 0x1128
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;                        // 0x00
    void* p08;                              // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// noalias (non-original): link-time code generation knew that this callee only writes the two results.
__declspec(noalias) int sub_0000000140180A70(Unit* pUnit, int* pX, int* pY);   // 0x0000000140180A70
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
void* MISSILE_CreateClientMissile(D2MissileStrc* pParams, int nArg2);   // 0x0000000140110210
Unit* PLAYER_GetWeaponForSkill(Unit* pUnit);   // 0x000000014023B720
unsigned short sub_000000014022D2B0(unsigned char nVersion, unsigned int nClassId);   // 0x000000014022D2B0

__forceinline unsigned char GetVersion(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

__forceinline int Evaluate(unsigned char nVersion, Unit* pUnit, const int& nCalc, int nSkill, int nLevel)
{
    return sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkill, nLevel);
}

__forceinline int GetX(Unit* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->path->staticX;
    default:
        if (pUnit->path)
            return pUnit->path->nX;
        return 0;
    }
}

__forceinline int GetY(Unit* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->path->staticY;
    default:
        if (pUnit->path)
            return pUnit->path->nY;
        return 0;
    }
}

__forceinline int GetMissileCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nMissilesTxtRecordCount;
}

__forceinline int GetWeaponClass(Unit* pUnit)
{
    Unit* pWeapon = PLAYER_GetWeaponForSkill(pUnit);
    if (pWeapon)
        return sub_000000014022D2B0(pWeapon->nVersion, static_cast<unsigned int>(pWeapon->nClassId));
    return 0;
}

// Makes a short direction longer.
__forceinline void ScaleUp(int* pX, int* pY)
{
    int nLength = *pX * *pX + *pY * *pY;
    if (nLength < 4)
    {
        *pX *= 4;
        *pY *= 4;
        nLength = *pX * *pX + *pY * *pY;
    }
    if (nLength < 16)
    {
        *pX *= 2;
        *pY *= 2;
    }
}

// Turns the direction by a right angle and makes it about one step long.
__forceinline void TurnAndScaleDown(int* pX, int* pY)
{
    int nY = *pY;
    int nX = -*pX;
    while (nX * nX + nY * nY > 3)
    {
        nY /= 2;
        nX /= 2;
    }
    *pX = nY;
    *pY = nX;
}

// Client side of a skill that fires a row of missiles: they aim at points in a line across the direction to the target.
// 0x00000001401B6F00
int sub_00000001401B6F00(Unit* pUnit, int nSkill, int nLevel)
{
    if (pUnit)
        pUnit->flags |= 0x40;

    auto nVersion = GetVersion(pUnit);
    auto pSkill = sub_0000000140067390(nVersion, nSkill);
    if (!pSkill)
        return 0;

    int nMissile = pSkill->wCltMissileA;
    if (GetWeaponClass(pUnit) != 1)
    {
        short wCltMissileB = pSkill->wCltMissileB;
        if (wCltMissileB >= 0)
            nMissile = wCltMissileB;
    }
    if (nMissile < 0 || nMissile >= GetMissileCount(nVersion))
        return 0;

    int nCount = Evaluate(nVersion, pUnit, pSkill->nCalc1, nSkill, nLevel);
    int nX, nY;
    if (!sub_0000000140180A70(pUnit, &nX, &nY))
        return 0;

    int nDeltaX = nX - GetX(pUnit), nDeltaY = nY - GetY(pUnit);
    ScaleUp(&nDeltaX, &nDeltaY);
    TurnAndScaleDown(&nDeltaX, &nDeltaY);
    nX -= nDeltaX * nCount / 2;
    nY -= nDeltaY * nCount / 2;

    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x820;
    tParams.pOwner = reinterpret_cast<D2UnitStrc*>(pUnit);
    tParams.pOrigin = reinterpret_cast<D2UnitStrc*>(pUnit);
    tParams.nSkill = nSkill;
    tParams.nSkillLevel = nLevel;
    tParams.nMissile = nMissile;
    tParams.nActivateFrame = Evaluate(nVersion, pUnit, pSkill->dwCalc2, nSkill, nLevel);
    if (nCount > 0)
    {
        unsigned long long nLeft = static_cast<unsigned int>(nCount);
        do
        {
            tParams.nTargetX = nX;
            tParams.nTargetY = nY;
            MISSILE_CreateClientMissile(&tParams, 0);
            nX += nDeltaX;
            nY += nDeltaY;
        } while (--nLeft);
    }
    return 1;
}
