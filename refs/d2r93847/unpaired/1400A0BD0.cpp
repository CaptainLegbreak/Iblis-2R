// 0x00000001400A0BD0  Source/D2Client/Game/AchievementTable.cpp
// D2R-only (achievements): after a player picks up an item of primary type 7, counts the type-7 items in the
// player's inventory that are in mode 0 on inventory page 0 or 4, and reports the count as achievement stat 0x20
// (0x1409FCD10). Achievements are reported only while the platform services are present (0x1409EDDB0), 0x140077DA0
// is off and the enabled flag (0x142A269E9) is set; both sites verify the table was loaded (0x142A269E8).
#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs a verification site carries the BC_VERIFY details: the detailed five-field record, not D2AssertSite

struct D2UnitStrc;
struct D2InventoryStrc;

int sub_00000001409EDDB0();   // 0x00000001409EDDB0
bool sub_0000000140077DA0();   // 0x0000000140077DA0
void sub_00000001409FCD10(int nUnitId, unsigned char nStat, unsigned long long nValue);   // 0x00000001409FCD10
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
unsigned char ITEMS_GetInvPage(D2UnitStrc* pItem);   // 0x000000014036CFE0
int ITEMS_GetPrimaryType(D2UnitStrc* pUnit); // 0x0000000140372C90
D2UnitStrc* sub_0000000140388C10_GetFirstItem(D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038ABA0_GetNextItem(D2UnitStrc* pItem);   // 0x000000014038ABA0

extern bool g_0000000142A269E8;   // 0x0000000142A269E8
extern bool g_0000000142A269E9;   // 0x0000000142A269E9

inline bool ACHIEVEMENTS_IsAvailable()
{
    return sub_00000001409EDDB0() && !sub_0000000140077DA0() && g_0000000142A269E9;
}

// 0x00000001400A0BD0
void sub_00000001400A0BD0(int nUnitId, D2UnitStrc* pItem)
{
    if (!ACHIEVEMENTS_IsAvailable())
    {
        return;
    }

    bool bBreak = false;
    if (!g_0000000142A269E8)
    {
        bBreak = [](...) -> bool
        {
#line 362 "D2Client\\src\\Game\\AchievementTable.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Achievement table hasn't been registered. Cannot NotifyInsertItem.\"", "Verification Failed", "BC_VERIFY: s_IsRegistered" };
            return D2_ReportAssertMessage(&site, "Achievement table hasn't been registered. Cannot NotifyInsertItem.");
        }();
    }
    else if (pItem && ITEMS_GetPrimaryType(pItem) == 7)
    {
        D2UnitStrc* pPlayer = sub_000000014009A480_GetPlayer(nUnitId);
#line 370 "D2Client\\src\\Game\\AchievementTable.cpp"
        D2InventoryStrc* pInventory = UNITS_GetInventory(pPlayer, __FILE__, __LINE__);
        if (!pInventory)
        {
            return;
        }

        unsigned long long nCount = 0;
        for (D2UnitStrc* pInvItem = sub_0000000140388C10_GetFirstItem(pInventory); pInvItem; pInvItem = sub_000000014038ABA0_GetNextItem(pInvItem))
        {
            if (ITEMS_GetPrimaryType(pInvItem) == 7 && UNITS_GetUnitMode(pInvItem) == 0)
            {
                const unsigned char nPage = ITEMS_GetInvPage(pInvItem);
                if (nPage == 0 || nPage == 4)
                {
                    ++nCount;
                }
            }
        }

        if (!ACHIEVEMENTS_IsAvailable())
        {
            return;
        }

        if (!g_0000000142A269E8)
        {
            bBreak = [](...) -> bool
            {
#line 121 "D2Client\\src\\Game\\AchievementTable.cpp"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Achievement table hasn't been registered. Cannot SetProgress.\"", "Verification Failed", "BC_VERIFY: s_IsRegistered" };
                return D2_ReportAssertMessage(&site, "Achievement table hasn't been registered. Cannot SetProgress.");
            }();
        }
        else
        {
            sub_00000001409FCD10(nUnitId, 0x20, nCount);
        }
    }

    if (bBreak)
    {
        __debugbreak();
    }
}
