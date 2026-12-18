// 0x000000014021AC50  Source/D2Client/Unit/PlrSkills.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex PLRSKILLS_EndState (1.14d): the client drops a state from a unit: frees its stat list,
// plays the off sound, restores colour and overlays. D2R takes the unit out of the skills manager's list at +0x228
// for state 1, and either resets the transform or refreshes the animation rate.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2SeedStrc;
struct D2SkillsManager;

struct D2StatesTxt
{
    char _unk0x00[0x2];
    short wOverlay[2];                               // +0x02
    char _unk0x06[0x6];
    short wRemoveOverlay;                            // +0x0C
    char _unk0x0E[0x2];
    unsigned char nStateFlags10;                     // +0x10
    char _unk0x11[0x10];
    unsigned char nColorShift;                       // +0x21
    char _unk0x22[0x6];
    short wOffSound;                                 // +0x28
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2StatesTxt* sub_000000014021B0C0(unsigned char, int);   // 0x000000014021B0C0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F6E40(D2StatListStrc* pStatList);   // 0x00000001402F6E40
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pArg);   // 0x00000001402F7920
void sub_00000001402F4180(unsigned char nDataFlag, D2StatListStrc* pStatList);   // 0x00000001402F4180
void sub_00000001401A0780(int nValue, D2UnitStrc* pUnit, int a3, int a4, bool a5);   // 0x00000001401A0780
// iblis: differs the second argument is the unit the sound plays on (mov rdx, rdi), a pointer, not an int
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_000000014021B470(D2UnitStrc* pUnit);   // 0x000000014021B470
int sub_00000001403D7340(unsigned char nDataSet, int nOverlay);   // 0x00000001403D7340
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
void sub_0000000140150280(D2UnitStrc* pUnit, int nOverlay, int nParam1, int nParam2, int nParam3, int nParam4, int nParam5);   // 0x0000000140150280
void sub_000000014021B400(D2UnitStrc* pUnit, int nOverlay);   // 0x000000014021B400
D2SkillsManager* sub_0000000140362360();   // 0x0000000140362360
void sub_00000001400980E0(void* pContainer, D2UnitStrc* const& pUnit);   // 0x00000001400980E0
void sub_000000014021B850(D2UnitStrc* pUnit);   // 0x000000014021B850
void sub_0000000140350B40(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140350B40

// 0x000000014021AC50
void PLRSKILLS_EndState(D2UnitStrc* pUnit, int nState)
{
#line 1458 "D2Client\\src\\Unit\\PlrSkills.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
    {
        return;
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2StatesTxt* pStatesTxtRecord = sub_000000014021B0C0(nDataSet, nState);
    if (!pStatesTxtRecord)
    {
        return;
    }

    if (STATES_CheckState(pUnit, nState))
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nState);
        if (pStatList && nState == sub_00000001402F6E40(pStatList))
        {
            sub_00000001402F7920_Forward(pUnit, pStatList);
            sub_00000001402F4180(nDataSet, pStatList);
        }

        if (pStatesTxtRecord->wOffSound >= 0)
        {
            sub_00000001401A0780(pStatesTxtRecord->wOffSound, pUnit, 0, 0, false);
        }
    }

    STATES_ToggleState(pUnit, nState, 0);
    if (pStatesTxtRecord->nColorShift)
    {
        sub_000000014021B470(pUnit);
    }

    if (pStatesTxtRecord->wRemoveOverlay >= 0)
    {
        int nOverlay = pStatesTxtRecord->wRemoveOverlay;
        if (nOverlay != -1)
        {
            const int nVariants = sub_00000001403D7340(UNITS_GetDataSet(pUnit), nOverlay);
            D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);
            nOverlay += SEED_RollLimitedRandomNumber(pSeed, nVariants);
        }

        sub_0000000140150280(pUnit, nOverlay, 4, 0, -1, -1, 0);
    }

    if (pStatesTxtRecord->wOverlay[0] >= 0)
    {
        sub_000000014021B400(pUnit, pStatesTxtRecord->wOverlay[0]);
    }

    if (pStatesTxtRecord->wOverlay[1] >= 0)
    {
        sub_000000014021B400(pUnit, pStatesTxtRecord->wOverlay[1]);
    }

    if (nState == 1)
    {
        D2SkillsManager* pSkillsManager = sub_0000000140362360();
        D2UnitStrc* pEntry = pUnit;
        sub_00000001400980E0(reinterpret_cast<char*>(pSkillsManager) + 0x228, pEntry);
    }

    if (pStatesTxtRecord->nStateFlags10 & gdwBitMasks[4])
    {
        sub_000000014021B850(pUnit);
    }
    else
    {
        sub_0000000140350B40(pUnit, "D2Client\\src\\Unit\\PlrSkills.cpp", 1519);
    }
}
