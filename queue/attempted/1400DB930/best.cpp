// Starts a unit's walk or run: ends the skill it was using, works out its speed and, where that or its target changed, asks for a new path.
#include "D2Assert.h"
#include <intrin.h>

struct Kind_1400DB810
{
    char pad00[0x29];
    unsigned char nFlags;                   // 0x29
};
struct D2SkillStrc
{
    Kind_1400DB810* pSkillsTxt;                 // 0x00
};
struct D2SkillListStrc
{
    char pad00[0x08];
    short** pLeftSkill;                     // 0x08
    char pad10[0x18 - 0x10];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2PlayerDataStrc
{
    char pad000[0x1CC];
    int n1CC;                               // 0x1CC
};
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char pad00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
    int nTargetType;                       // 0x78
    int nTargetId;                       // 0x7C
    char pad80[0xA0 - 0x80];
    int bCollisionValid;              // 0xA0 (the tree's name; here it holds the speed)
};
struct D2StatListExStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char pad00C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char pad018[0x38 - 0x18];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char pad040[0x88 - 0x40];
    D2StatListExStrc* stats;                // 0x088
    char pad090[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0x1BD - 0x108];
    unsigned char nVersion;                 // 0x1BD
};
struct Object_1400DB810
{
    unsigned int nFlags;                    // 0x00
    char pad04[0x08 - 0x04];
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* p10;                        // 0x10
    char pad18[0x28 - 0x18];
    short** ppValue;                        // 0x28
};
struct SlotFlag_0000000141D22FE1
{
    bool bActive;
    char unknown[15];
};
struct Record_14006E750
{
    char pad00[0x3C];
    unsigned char nRunSpeed;                // 0x3C
};
struct StatRecord;
struct Resource_1400F39F0;

extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
int sub_00000001400677B0(void* pHandle);   // 0x00000001400677B0
int sub_00000001400DB6B0(Resource_1400F39F0* pObject);   // 0x00000001400DB6B0
int sub_000000014006C480(void* pOwner);   // 0x000000014006C480
Record_14006E750* sub_000000014006E750(unsigned char nVersion, int nClass);   // 0x000000014006E750
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
struct StatList;
int GetTotal(StatList*, int, StatRecord*);   // 0x000000014020BB70
D2UnitStrc* sub_000000014006C8A0(D2UnitStrc* pUnit);   // 0x000000014006C8A0
// iblis: differs what it returns is compared with a unit here
void sub_00000001400DB0E0(Resource_1400F39F0* pObject);   // 0x00000001400DB0E0

inline D2SkillStrc* SKILLS_GetUsedSkill(const D2SkillListStrc* pSkills)
{
    if (!pSkills)
        return nullptr;
    return pSkills->pUsedSkill;
}
inline int STATLIST_GetUnitStat(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListExStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStats), (nStat << 16) + nLayer, pRecord);
}
inline D2DynamicPathStrc* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}
inline void PATH_SetTarget(D2DynamicPathStrc* pPath, D2UnitStrc* pTarget)
{
    pPath->pTargetUnit = pTarget;
    if (pTarget)
    {
        pPath->nTargetType = pTarget->dwUnitType;
        pPath->nTargetId = pTarget->dwUnitId;
    }
}
inline int PLAYER_Get1CC(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0 && pUnit->pPlayerData)
        return pUnit->pPlayerData->n1CC;
    return 0;
}
// 0, kept scrambled and worked out at run time: the original stores the constant and reads it back (+0x1B6, +0x1BE), which takes a volatile.
inline int GetScrambledZero()
{
    volatile unsigned int nScrambled = 0x3C3E6E62;
    unsigned int nValue = nScrambled;
    nValue += 0xEB5CCADE;
    nValue = _rotr(nValue, 1);
    nValue -= 0x1A30903B;
    nValue = _rotr(nValue, 3);
    nValue ^= 0xBF33A18C;
    return (int)nValue;
}

// 0x00000001400DB930
int sub_00000001400DB930(Object_1400DB810* pObject)
{
    int bChanged = 0;
    D2_ASSERT(pObject->pOwner);
    D2SkillStrc* pSkill = SKILLS_GetUsedSkill(pObject->pOwner->pSkills);
    if (pObject->p10 && pSkill && (pSkill->pSkillsTxt->nFlags & 8))
        g_0000000141D22FE1[(unsigned int)sub_00000001400677B0(pObject->pOwner)].bActive = false;
    if (sub_00000001400DB6B0((Resource_1400F39F0*)pObject))
    {
        D2_ASSERT(pObject->pOwner);
        pObject->ppValue = pObject->pOwner->pSkills->pLeftSkill;
        if (sub_000000014006C480(pObject->pOwner))
        {
            const int nBase = sub_000000014006E750(!pObject->pOwner ? 0 : pObject->pOwner->nVersion, !pObject->pOwner ? 0xFFFFFFFF : pObject->pOwner->dwClassId)->nRunSpeed << 8;
            D2DynamicPathStrc* pPath = UNITS_GetPath(pObject->pOwner);
            const int nSpeed = STATLIST_GetUnitStat(pObject->pOwner, 0x43, 0) * nBase / 100;
            const int bRun = pObject->nFlags & 0x40;
            if (pPath->bCollisionValid == nSpeed)
            {
                if (bRun)
                    bChanged = 1;
            }
            else
            {
                if (!bRun)
                    bChanged = 1;
            }
            if (pObject->p10)
            {
                D2UnitStrc* pCurrent = sub_000000014006C8A0(pObject->pOwner);
                D2UnitStrc* pTarget = pObject->p10;
                if (pTarget != pCurrent || bChanged)
                {
                    PATH_SetTarget(pPath, pTarget);
                    pObject->nFlags |= 0x80;
                }
            }
            else if (!(pObject->nFlags & 0x20))
            {
                if (PLAYER_Get1CC(pObject->pOwner) != GetScrambledZero())
                    return 1;
                pObject->nFlags |= 0x80;
            }
            sub_00000001400DB0E0((Resource_1400F39F0*)pObject);
        }
    }
    return 1;
}
