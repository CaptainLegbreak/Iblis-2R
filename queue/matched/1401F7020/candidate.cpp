// SKILLS_StartMultiTarget
// After Iblis-Codex's SKILLS_StartMultiTarget (1.14d 0x004F4170, Source/D2Client/Unknown_004F4170.cpp): counts the
// targets in the skill's range, clamps the count to the skill's limits and turns the unit towards its target.
#include "D2Assert.h"

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Object_1402019A0;
struct Mover_14026C0B0;
struct Object_00000001401B8EC0;
struct Item_00000001401B8EC0;

struct D2PathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x10 - 0x08];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                            // 0x24
    int nParam2;                            // 0x28
    int nTargetType;                        // 0x2C
    int nTargetGUID;                        // 0x30
};

struct D2SkillListStrc
{
    char _unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char _unk0x0C[0x38 - 0x0C];
    D2PathStrc* pPath;                      // 0x38
    char _unk0x40[0x100 - 0x40];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1401B7560
{
    char _unk0x000[0x84];
    int auraRange;                    // 0x84
    char _unk0x088[0x190 - 0x88];
    int dwCalc[4];                          // 0x190
};

struct Search_1401D53E0
{
    void* pFound;                           // 0x00
    int nIndex;                             // 0x08
    void* pFallback;                        // 0x10
    int nKeyA;                              // 0x18
    int nKeyB;                              // 0x1C
    int nCount;                             // 0x20
};

struct PointU_14028BD30
{
    unsigned int x;
    unsigned int y;
};

struct PointI_14028BD30
{
    int x;
    int y;
};

int sub_00000001401B7A20(void* pObject);   // 0x00000001401B7A20
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* sub_0000000140076480(D2UnitStrc* pUnit);   // 0x0000000140076480
// iblis: differs the same object, seen through the types this unit names
void sub_00000001401B82C0(void* pRoot, int nX, int nY, int nRange, int nFlags, int (*pfnVisit)(void*, void*), void* pArgs, int nMode);   // 0x00000001401B82C0
// iblis: differs the callback and its argument differ by caller; here a found-unit search and a counter
int sub_00000001401B8EC0(Object_00000001401B8EC0* pObject, Item_00000001401B8EC0* pItem);   // 0x00000001401B8EC0
int sub_00000001401B8EB0(void* pObject, void* pArgs);   // 0x00000001401B8EB0
// iblis: differs declared with the callback type the search takes
void sub_000000014028BD30(PointU_14028BD30 tFrom, PointU_14028BD30 tTo, PointI_14028BD30* pStep, unsigned int* pDirection);   // 0x000000014028BD30
void sub_000000014026C0B0(Mover_14026C0B0* pThis, float fValue);   // 0x000000014026C0B0

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}

inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    return pUnit->pSkills->pUsedSkill;
}

inline int SKILLS_EvaluateSkillFormula(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline D2UnitStrc* SKILLS_ScanFindUnit(D2UnitStrc* pUnit, int nRange, int* pCount)
{
    Search_1401D53E0 tSearch;
    tSearch.pFound = nullptr;
    tSearch.nIndex = -1;
    tSearch.pFallback = nullptr;
    tSearch.nKeyA = -1;
    tSearch.nKeyB = -1;
    tSearch.nCount = 0;
    sub_00000001401B82C0(pUnit, 0, 0, nRange, 0xA283, (int (*)(void*, void*))sub_00000001401B8EC0, &tSearch, 0);
    tSearch.pFound = !tSearch.pFound ? tSearch.pFallback : tSearch.pFound;
    *pCount = tSearch.nCount;
    return static_cast<D2UnitStrc*>(tSearch.pFound);
}

inline int SKILLS_ScanCount(D2UnitStrc* pUnit, int nRange)
{
    int nCount = 0;
    sub_00000001401B82C0(pUnit, 0, 0, nRange, 0xA783, sub_00000001401B8EB0, &nCount, 0);
    return nCount;
}

__forceinline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nStaticX;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nStaticY;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->wPosY;
        return 0;
    }
}

__forceinline void PATH_SetDirectionToPoint(D2PathStrc* pPath, int nX, int nY)
{
    PointU_14028BD30 tTo{(static_cast<unsigned int>(nX) << 16) + 0x8000u, (static_cast<unsigned int>(nY) << 16) + 0x8000u};
    PointU_14028BD30 tFrom;
    memcpy(&tFrom, pPath, sizeof(tFrom));
    PointI_14028BD30 tStep;
    unsigned int nDirection;
    sub_000000014028BD30(tFrom, tTo, &tStep, &nDirection);
    sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(pPath), static_cast<float>(static_cast<unsigned char>(nDirection)));
}

__forceinline void UNITS_SetDirectionToPoint(D2UnitStrc* pUnit, int nX, int nY)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (pUnit->pPath)
        PATH_SetDirectionToPoint(pUnit->pPath, nX, nY);
}

// 0x00000001401F7020
int SKILLS_StartMultiTarget(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    if (!sub_00000001401B7A20(pUnit))
        return 0;

    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(nVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
        return 0;

    const int nRange = SKILLS_EvaluateSkillFormula(nVersion, pUnit, pSkillsTxtRecord->auraRange, nSkillId, nSkillLevel);
    D2UnitStrc* pTarget = sub_0000000140076480(pUnit);
    int nCount = 0;
    if (!pTarget)
        pTarget = SKILLS_ScanFindUnit(pUnit, nRange, &nCount);
    else
        nCount = SKILLS_ScanCount(pUnit, nRange);

    int nMin = SKILLS_EvaluateSkillFormula(nVersion, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
    const int nMax = SKILLS_EvaluateSkillFormula(nVersion, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nMin > nMax)
        nMin = nMax;

    nCount = nCount > nMin ? nCount : nMin;
    nCount = nCount < nMax ? nCount : nMax;
    pSkill->nParam1 = nCount;

    if (pTarget)
    {
        pSkill->nTargetType = pTarget->dwUnitType;
        pSkill->nTargetGUID = pTarget->dwUnitId;
        UNITS_SetDirectionToPoint(pUnit, UNITS_GetX(pTarget), UNITS_GetY(pTarget));
    }
    else
    {
        pSkill->nTargetType = 1;
        pSkill->nTargetGUID = -1;
    }

    return 1;
}
