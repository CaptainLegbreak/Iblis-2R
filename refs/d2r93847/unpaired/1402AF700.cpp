// 0x00000001402AF700  Source/D2Client/Skills/SkillsAma.cpp
// D2R-only client start function 57 (skills.txt cltstfunc), used by Mirrored Blades: aims at the skill target (or
// one 0x140213C90 finds); the used skill keeps the first calc twice (+0x24, +0x28) and the target's type and id
// (+0x2C, +0x30), and the unit faces the target. Without any target both values are cleared.

struct D2DynamicPathStrc;
struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                            // +0x10
    int nY;                                            // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                           // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc1;                                     // +0x190
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int n24;                                         // +0x24
    int n28;                                         // +0x28
    int nTargetType;                                 // +0x2C
    int nTargetGUID;                                 // +0x30
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_00000001402153E0(D2UnitStrc* pUnit);   // 0x00000001402153E0
D2UnitStrc* sub_000000014009A570_GetSkillTarget(D2UnitStrc* pUnit);   // 0x000000014009A570
D2UnitStrc* sub_0000000140213C90(D2UnitStrc* pUnit, int nParam1, int nParam2, int nRange, int nFlags, int nParam5, void* pParam6);   // 0x0000000140213C90
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void PATH_FacePoint(D2DynamicPathStrc* pPath, int nX, int nY, int bImmediate);   // 0x00000001403416C0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330

// 0x00000001402AF700
int sub_00000001402AF700(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    const int nRange = sub_00000001402153E0(pUnit);
    D2UnitStrc* pTarget = sub_000000014009A570_GetSkillTarget(pUnit);
    if (!pTarget)
    {
        pTarget = sub_0000000140213C90(pUnit, 0, 0, nRange, 0x20003, -1, nullptr);
        if (!pTarget)
        {
            pSkill->n24 = 0;
            pSkill->n28 = 0;
            return 1;
        }
    }

    const int nValue = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxtRecord->dwCalc1, nSkillId, nSkillLevel);
    pSkill->n24 = nValue;
    pSkill->n28 = nValue;

    int nY;
    switch (static_cast<int>(pTarget->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        nY = pTarget->pStaticPath->nY;
        break;
    default:
        nY = pTarget->pDynamicPath ? PATH_GetYPosition(pTarget->pDynamicPath) : 0;
        break;
    }

    int nX = 0;
    switch (pTarget->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nX = pTarget->pStaticPath->nX;
        break;
    default:
        if (pTarget->pDynamicPath)
        {
            nX = PATH_GetXPosition(pTarget->pDynamicPath);
        }
        break;
    }

    D2DynamicPathStrc* pPath = sub_000000014034AE80(pUnit);
    PATH_FacePoint(pPath, nX, nY, 0);
    pSkill->nTargetType = UNITS_GetUnitType(pTarget);
#line 215 "D2Client\\src\\Skills\\SkillsAma.cpp"
    pSkill->nTargetGUID = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    return 1;
}
