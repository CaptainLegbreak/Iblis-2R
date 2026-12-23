#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    float fDelay;                    // 0x24
    char unk0x28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char unk0x70[0x60];
    D2StatListStrc* pFirstList;             // 0xD0
    D2StatListStrc* pSecondList;            // 0xD8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x8];
    int mode;                         // 0x00C
    char unk0x10[0x114];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                  // 0x128
    char unk0x12C[0x91];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SkillsTxt
{
    char unk0x000[0x74];
    short wAuraStat;                        // 0x074
    char unk0x76[0xA];
    unsigned int dwAuraLenCalc;             // 0x080
    char unk0x84[0x1AB];
    unsigned char n22F;                 // 0x22F
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char version, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
struct StatList;
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
struct Unit140255130;
void Gfx(Unit140255130* pUnit, int nState);   // 0x000000014029D440
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
struct List;
void STATLIST_FreeStatList(unsigned char nVersion, List* pStatList);   // 0x0000000140253270

inline bool SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->dwFlagEx & 0x10000)
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

inline unsigned char UNITS_GetItemsTxtVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (!pStatList)
        return;
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = static_cast<float>(nExpireFrame);
}

// What the skill's code keeps by reference for the step below.
struct SkillChargeStep
{
    D2UnitStrc*& pUnit;                     // 0x00
    D2GameStrc*& pGame;                     // 0x08
    int& nSkillId;                          // 0x10
    int& n22F;                          // 0x18
    bool& bRenewOnly;                       // 0x20
    D2SkillsTxt*& pSkillsTxt;               // 0x28
    D2StatListStrc*& pStatList;             // 0x30
    bool& bUsed;                            // 0x38
    short& nState;                          // 0x40
    int& nCalcSkillId;                      // 0x48
    int& nSkillLevel;                       // 0x50
};

// Takes a skill's cost from the charges that a state on the unit holds: it shows what is left, or ends the state.
// 0x000000014044B760
void sub_000000014044B760(SkillChargeStep* pStep)
{
    if (SUNIT_IsDead(pStep->pUnit))
        return;
    D2SkillsTxt* pUsedSkillsTxt = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pStep->pGame->nItemsTxtVersion, pStep->nSkillId));
    pStep->n22F -= !pStep->bRenewOnly && pUsedSkillsTxt ? pUsedSkillsTxt->n22F : 0;
    if (pStep->n22F > 0 && pStep->pSkillsTxt)
    {
        pStep->bUsed = true;
        if (pStep->pStatList)
            STATLIST_SetStatValue(pStep->pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pStep->pStatList), pStep->pSkillsTxt->wAuraStat, pStep->n22F, 0);
        sub_000000014029D1C0(pStep->pUnit, pStep->nState, 1);
        Gfx(reinterpret_cast<Unit140255130*>(pStep->pUnit), pStep->nState);
        if (pStep->bRenewOnly)
        {
            const int nLength = sub_00000001402C1610(pStep->pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pStep->pUnit), pStep->pSkillsTxt->dwAuraLenCalc, pStep->nCalcSkillId, pStep->nSkillLevel);
            const int nExpireFrame = pStep->pGame->dwGameFrame + nLength;
            STATLIST_SetExpireFrame(pStep->pStatList, nExpireFrame);
            Event(pStep->pGame, pStep->pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
        }
    }
    else
    {
        D2StatListStrc* pStatList = pStep->pStatList;
        sub_0000000140252850(UNITS_GetItemsTxtVersion(pStep->pUnit), reinterpret_cast<void*>(pStatList));
        if (pStep->pStatList && pStep->pStatList->dwFlags >= 0)
            STATLIST_FreeStatList(pStep->pGame->nItemsTxtVersion, reinterpret_cast<List*>(pStep->pStatList));
    }
}
