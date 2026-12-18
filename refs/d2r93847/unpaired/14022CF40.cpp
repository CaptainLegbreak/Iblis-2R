// iblis: std:c++17
// 0x000000014022CF40  Source/D2Client/Skills/SkillsPal.cpp
// SKILLSPAL_DrawMotionTrail. Adapted from Iblis-Codex's SKILLSPAL_DrawMotionTrail (1.14d 0x004C9990,
// Source/D2Client/SKILLS/SkillsPal.cpp): D2R verifies the used skill and steps the frame through the sequence-frame
// accessors.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int UNITS_GetClientCoordX(const D2UnitStrc* pUnit);   // 0x000000014034AF60
int UNITS_GetClientCoordY(const D2UnitStrc* pUnit);   // 0x000000014034AFB0
void sub_0000000140343300(D2UnitStrc* pUnit, int* pVelocityX, int* pVelocityY);   // 0x0000000140343300
int sub_0000000140901D90();   // 0x0000000140901D90
int UNITS_GetCurrentSequenceFrame(const D2UnitStrc* pUnit);   // 0x0000000140349560
void UNITS_SetCurrentSequenceFrame(D2UnitStrc* pUnit, int nFrame);   // 0x000000014034DA20
int UNITS_GetPrecisionX(const D2UnitStrc* pUnit);   // 0x0000000140349D90
int UNITS_GetPrecisionY(const D2UnitStrc* pUnit);   // 0x0000000140349DE0
void sub_00000001406BBD30(int nX, int nY, int nUnused, int* pX, int* pY, int nFlags);   // 0x00000001406BBD30
int PLAYER_GetScreenOffsetX();   // 0x00000001400B9B20
int PLAYER_GetScreenOffsetY();   // 0x00000001400B9B70
void sub_0000000140150950(D2UnitStrc* pUnit, int nArg, int nX, int nY, int nArg5, int nArg6);   // 0x0000000140150950

// 0x000000014022CF40
void SKILLSPAL_DrawMotionTrail(D2UnitStrc* pUnit, int nArg, int bReverse)
{
    D2SkillStrc* hSkill = UNITS_GetUsedSkill(pUnit);
    if (!hSkill)
    {
        if ([](...) -> bool
        {
#line 268 "D2Client\\src\\Skills\\SkillsPal.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: hSkill" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
        return;
    }

    const int nClientX = UNITS_GetClientCoordX(pUnit);
    const int nClientY = UNITS_GetClientCoordY(pUnit);
    int nVelocityX = 0;
    int nVelocityY = 0;
    sub_0000000140343300(pUnit, &nVelocityX, &nVelocityY);

    if (bReverse)
    {
        if (nVelocityY < 0)
        {
            return;
        }
    }
    else if (nVelocityY >= 0)
    {
        return;
    }

    const int nAbsX = nVelocityX < 0 ? -nVelocityX : nVelocityX;
    const int nAbsY = nVelocityY < 0 ? -nVelocityY : nVelocityY;
    int nLength;
    if (nAbsX > nAbsY)
    {
        nLength = (nAbsY + 2 * nAbsX) / 2;
    }
    else
    {
        nLength = (nAbsX + 2 * nAbsY) / 2;
    }
    if (!nLength)
    {
        nLength = 1;
    }

    const int nStepX = 15 * nVelocityX / nLength;
    const int nStepY = 15 * nVelocityY / nLength;
    const int bPerspective = sub_0000000140901D90();
    const int nStartFrame = UNITS_GetCurrentSequenceFrame(pUnit);
    int nFrame = nStartFrame;
    const int nCount = hSkill->nParam1;
    for (int i = 0; i < nCount; ++i)
    {
        int nX = 0;
        int nY = 0;
        --nFrame;
        if (nFrame < 0)
        {
            nFrame += 8;
        }
        UNITS_SetCurrentSequenceFrame(pUnit, nFrame);

        if (bPerspective)
        {
            sub_00000001406BBD30(UNITS_GetPrecisionX(pUnit), UNITS_GetPrecisionY(pUnit), 0, &nX, &nY, 0);
            nX += PLAYER_GetScreenOffsetX();
            nY += PLAYER_GetScreenOffsetY();
        }
        else
        {
            nX = nClientX;
            nY = nClientY;
        }

        if (bReverse)
        {
            nX -= (nCount - i) * nStepX;
            nY -= (nCount - i) * nStepY;
        }
        else
        {
            nX -= (i + 1) * nStepX;
            nY -= (i + 1) * nStepY;
        }

        sub_0000000140150950(pUnit, nArg, nX, nY, 1, 0);
    }

    UNITS_SetCurrentSequenceFrame(pUnit, nStartFrame);
}
