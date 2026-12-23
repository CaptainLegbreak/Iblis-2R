#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2MissileDataStrc
{
    char unk0x00[0xA];
    short nFrames;                          // 0x0A
    char unk0x0C[0x4];
    short nTotalFrames;                     // 0x10
    char unk0x12[0x2];
    float flCurrentFrame;                   // 0x14
};
struct D2DynamicPathStrc
{
    char unk0x00[0xBC];
    unsigned char nDistance;                // 0xBC
    unsigned char nLevel;             // 0xBD
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x8];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x18[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x40[0x28];
    short nAnimationSpeed;                       // 0x068
    char unk0x6A[0x153];
    unsigned char nVersion;                 // 0x1BD
};
struct D2SkillsTxt
{
    char unk0x000[0x190];
    unsigned int dwCalc[4];                 // 0x190
};
struct D2MissilesTxt
{
    char unk0x000[0x60];
    int nBaseFrames;                        // 0x060
    char unk0x064[0x13C];
    unsigned char nAnimSpeed;               // 0x1A0
};
struct Registry_14028B4C0
{
    char unk0x000[0x168];
    char tAnimSpeedEvent[1];                // 0x168
};
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Record_1400DD730;
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nMissile);   // 0x00000001400DD730
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char version, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor);   // 0x0000000140116EB0
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0

inline int D2Clamp(int nValue, int nMin, int nMax)
{
    return (nValue > nMin ? nValue : nMin) < nMax ? (nValue > nMin ? nValue : nMin) : nMax;
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}

inline D2MissilesTxt* MISSILE_GetTxtRecord(D2UnitStrc* pUnit, int nMissile)
{
    return reinterpret_cast<D2MissilesTxt*>(sub_00000001400DD730(!pUnit ? (unsigned char)0 : pUnit->nVersion, nMissile));
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void PATH_SetDistance(D2DynamicPathStrc* pPath, unsigned char nDistance)
{
    if (!pPath)
        return;
    if (nDistance >= 77)
        nDistance = 77;
    pPath->nLevel = nDistance;
    pPath->nDistance = nDistance;
}

struct D2UnitEvent
{
    D2UnitStrc* pUnit;                      // 0x00
};

inline void UNITS_SetAnimSpeed(D2UnitStrc* pUnit, int nAnimSpeed)
{
    pUnit->nAnimationSpeed = static_cast<short>(nAnimSpeed);
    Registry_14028B4C0* pRegistry = sub_000000014028B4C0();
    D2UnitEvent tEvent;
    tEvent.pUnit = pUnit;
    sub_00000001400780C0(pRegistry->tAnimSpeedEvent, &tEvent);
}

inline void MISSILE_SetFrames(D2MissileDataStrc* pMissileData, int nFrames)
{
    pMissileData->nFrames = static_cast<short>(D2Clamp(nFrames, -32768, 32767));
}

inline void MISSILE_SetTotalFrames(D2UnitStrc* pMissile, int nFrames)
{
    if (pMissile->dwUnitType != 3 || !pMissile->pMissileData)
        return;
    pMissile->pMissileData->nTotalFrames = static_cast<short>(D2Clamp(nFrames, -32768, 32767));
}

inline void MISSILE_SetCurrentFrame(D2UnitStrc* pMissile, int nFrame)
{
    if (pMissile->dwUnitType != 3 || !pMissile->pMissileData)
        return;
    pMissile->pMissileData->flCurrentFrame = static_cast<float>(40 * nFrame);
}

// Sets how many frames a flame missile lasts from its skill's first calculation (or from the missile's own value and the
// level), and fits its reach, its remaining frames and its animation speed to that.
// 0x00000001404782B0
int sub_00000001404782B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pMissile, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(UNITS_GetVersion(pUnit), nSkillId));
    if (!pSkillsTxt)
        return 0;
    D2MissilesTxt* pMissilesTxt = MISSILE_GetTxtRecord(pUnit, UNITS_GetClassId(pMissile));
    if (!pMissilesTxt)
        return 0;
    int nTotalFrames = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->dwCalc[0], nSkillId, nSkillLevel);
    if (nTotalFrames <= 0)
        nTotalFrames = pMissilesTxt->nBaseFrames + nSkillLevel - 1;
    nTotalFrames = D2Clamp(nTotalFrames, 1, 255);
    PATH_SetDistance(UNITS_GetDynamicPath(pMissile), nTotalFrames);
    if (pGame->nItemsTxtVersion == 3 && pMissile->dwUnitType == 3 && pMissile->pMissileData)
    {
        const int nNewFrames = sub_0000000140116EB0(pMissile->pMissileData->nFrames, nTotalFrames, pMissile->pMissileData->nTotalFrames);
        MISSILE_SetFrames(pMissile->pMissileData, nNewFrames);
    }
    UNITS_SetAnimSpeed(pMissile, D2Clamp((pMissilesTxt->nAnimSpeed << 8) / nTotalFrames, 0, 32767));
    MISSILE_SetTotalFrames(pMissile, nTotalFrames);
    MISSILE_SetCurrentFrame(pMissile, nTotalFrames);
    return 1;
}
