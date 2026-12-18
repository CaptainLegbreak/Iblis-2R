// 0x00000001404A7BC0  Source/D2Game/Ai/AiTactics.cpp
// D2R-only (AI tactics): has the unit use a skill in a given mode on a target and point: the mode is asserted below
// NUM_MONSTERMODES (line 240, refused otherwise); sets the used skill with a value D2RLoader's redirected call returns
// (sub_00000001404A7BC0_Unknown, original callee unknown), marks the unit (0x14034E790), sets the path flag and
// changes mode; when that fails the unit idles 10 frames.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2MonsterModeEvent
{
    int nMode;                                         // +0x00
    D2UnitStrc* pUnit;                                 // +0x08
    D2UnitStrc* pOwner;                                // +0x10
    int nX;                                            // +0x18
    int nY;                                            // +0x1C
    long long nUnk20;                                  // +0x20
    unsigned char nUnk28;                              // +0x28
    unsigned char nFlag;                               // +0x29
    unsigned short nUnk2A;                             // +0x2A
    unsigned int nUnk2C;                               // +0x2C
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
void sub_000000014034E790(D2UnitStrc* pUnit, int bOn);   // 0x000000014034E790
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent); // 0x00000001404471E0
int sub_00000001404A7BC0_Unknown(D2GameStrc* pGame);
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID); // 0x000000014033DCD0
void sub_000000014034F430(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue);   // 0x000000014034F430
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit); // 0x000000014034AE80
void sub_0000000140342890(D2DynamicPathStrc* pPath, bool bSet); // 0x0000000140342890
int sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue); // 0x00000001404475C0
// iblis: differs it returns int: this caller returns the result; the void declarations ignore it

// 0x00000001404A7BC0
int sub_00000001404A7BC0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char bMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY, unsigned char nFlag)
{
    if (bMode >= 16)
    {
        if ([](...) -> bool
        {
#line 240 "D2Game\\src\\Ai\\AiTactics.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: bMode < NUM_MONSTERMODES" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return 0;
    }

    D2MonsterModeEvent tEvent;
    sub_00000001404471E0_InitModeEvent(pUnit, bMode, &tEvent);
    const int nValue = sub_00000001404A7BC0_Unknown(pGame);
    D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, nSkillId, -1);
    sub_000000014034F430(pUnit, pSkill, nValue);
    sub_000000014034E790(pUnit, 1);
    sub_0000000140342890(sub_000000014034AE80(pUnit), true);
    tEvent.pOwner = pTarget;
    tEvent.nX = nX;
    tEvent.nY = nY;
    tEvent.nFlag = nFlag;
    if (sub_00000001404475C0_SetMode(pGame, &tEvent, 0))
    {
        return 1;
    }

    AITACTICS_Idle(pGame, pUnit, 10);
    return 0;
}
