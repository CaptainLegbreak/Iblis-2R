// 0x00000001401914B0  Source/D2Client/Game/TargetingController.cpp
// iblis: std:c++17
// D2R-only (controller targeting): scores pTarget for the player (0x14018B350, slot 8; with the controller in mode 3
// the player's class slot, and the bound skill's own score 0x14018D870 when that gives none) and, when it has a
// score, keeps it as the best of its target type (TargetingController::GetUnitTargetType, a blz::array of twelve
// {unit id, unit type, score} at +0xC20, array.h line 155) unless the current best still wins (0x140191130).
// Type 2 (objects) must also be in interact range (0x14034BC90). Ends comparing pTarget with pCurrent (0x140191130).
using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
};

struct ControllerManager;

struct TargetingBest
{
    int nUnitId;                                     // +0x00
    int nUnitType;                                   // +0x04
    float fScore;                                    // +0x08
};

struct TargetingBestArray
{
    TargetingBest aBest[12];

    __forceinline TargetingBest& operator[](Size n)
    {
        if (!(n < 12))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = 12;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return aBest[n];
    }
};

struct TargetingController
{
    char _unk0x000[0xC20];
    TargetingBestArray tBest;                        // +0xC20
};

float sub_000000014018B350(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, int nClassId);   // 0x000000014018B350
ControllerManager* sub_0000000140144640();   // 0x0000000140144640
unsigned int sub_000000014009A820(D2UnitStrc* pUnit);   // 0x000000014009A820
int sub_00000001401444C0(ControllerManager* pManager, unsigned int nSlot);   // 0x00000001401444C0
// iblis: differs called with 0x140144640's controller manager
int sub_00000001401440D0(ControllerManager* pManager, int nSlot);   // 0x00000001401440D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
float sub_000000014018D870(TargetingController* pController, D2UnitStrc* pUnit, void* pData, int nSkillId);   // 0x000000014018D870
int sub_000000014018E390_GetUnitTargetType(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x000000014018E390
// iblis: differs its definition (0x14018E390, submitted) takes the target unit; older declarations typed it TargetingEntry*
int sub_000000014034BC90(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014034BC90
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
bool sub_0000000140191130(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, D2UnitStrc* pOther);   // 0x0000000140191130
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330

// 0x00000001401914B0
bool sub_00000001401914B0(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, D2UnitStrc* pCurrent)
{
    float fScore = sub_000000014018B350(pController, pPlayer, pTarget, 8);
    ControllerManager* pManager = sub_0000000140144640();
    const unsigned int nSlot = sub_000000014009A820(pPlayer);
    if (sub_00000001401444C0(pManager, nSlot) == 3)
    {
#line 784 "D2Client\\src\\Game\\TargetingController.cpp"
        fScore = sub_000000014018B350(pController, pPlayer, pTarget, UNITS_GetUnitClassId(pPlayer, __FILE__, __LINE__));
        const int nSkillId = sub_00000001401440D0(pManager, nSlot);
        if (fScore == -1.0f && nSkillId != -1)
        {
            fScore = sub_000000014018D870(pController, pPlayer, pTarget, nSkillId);
        }
    }

    const int nType = sub_000000014018E390_GetUnitTargetType(pController, pPlayer, pTarget);
    if (fScore != -1.0f && (nType != 2 || sub_000000014034BC90(pPlayer, pTarget)))
    {
        D2UnitStrc* pBest = sub_000000014009A5D0_FindUnit(pController->tBest[nType].nUnitId, pController->tBest[nType].nUnitType);
        if (!pBest || sub_0000000140191130(pController, pPlayer, pTarget, pBest))
        {
#line 801 "D2Client\\src\\Game\\TargetingController.cpp"
            pController->tBest[nType].nUnitId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
            pController->tBest[nType].nUnitType = pTarget->dwUnitType;
            pController->tBest[nType].fScore = fScore;
        }
    }

    return sub_0000000140191130(pController, pPlayer, pTarget, pCurrent);
}
