// Adapted from Iblis-Codex SKILLITEM_pSpell06_AntidoteThawingPotion (1.14d, Source/D2Game/Skills/SkillItem.cpp) and
// D2MOO (MIT). D2R walks the two curse states with a range-for and returns a bool.
#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2UnitStrc;
struct D2StatListStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2ItemsTxt
{
    char _unk0x00[0x9A];
    short wCurseState[2];                            // +0x9A
};

struct D2DataTablesStrc
{
    char _unk0x000[0x298];
    unsigned long long nStates;                      // +0x298
};

void sub_00000001402F4180(unsigned char nDataSet, D2StatListStrc* pList); // 0x00000001402F4180
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pList); // 0x00000001402F7920
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the caller zero-extends the data set byte at the call (movzx ecx, [r14+0x106])
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);  // 0x0000000140314110
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
bool sub_000000014057FD80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x000000014057FD80

template <class T, class U>
static __forceinline T NarrowCount(U nValue)
{
    const T nNarrowValue = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nNarrowValue) == nValue && nNarrowValue >= 0);
    return nNarrowValue;
}

// 0x00000001405807B0
bool SKILLITEM_pSpell06_AntidoteThawingPotion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    const D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pItem, "D2Game\\src\\Skills\\SkillItem.cpp", 735));
#line 736 "D2Game\\src\\Skills\\SkillItem.cpp"
    D2_VERIFY(pItemsTxtRecord, false);

    bool bResult = false;
    for (const short& nCurseState : pItemsTxtRecord->wCurseState)
    {
        if (nCurseState < 0)
        {
            continue;
        }

        if (nCurseState > 0 && nCurseState < NarrowCount<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStates))
        {
            D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nCurseState);
            if (pStatList)
            {
                sub_00000001402F7920_Forward(pUnit, pStatList);
                sub_00000001402F4180(pGame->nDataSet, pStatList);
            }

            if (STATES_CheckState(pUnit, nCurseState))
            {
                STATES_ToggleState(pUnit, nCurseState, 0);
            }

            bResult = true;
        }
        else
        {
#line 744 "D2Game\\src\\Skills\\SkillItem.cpp"
            if ([](...) -> bool { static D2AssertSite site = { __FILE__, __LINE__, "", "Verification Failed" }; return D2_ReportAssert(&site); }()) __debugbreak();
        }
    }

    return sub_000000014057FD80(pGame, pUnit, pItem) || bResult;
}
