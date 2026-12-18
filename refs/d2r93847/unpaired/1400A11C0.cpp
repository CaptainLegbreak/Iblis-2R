// 0x00000001400A11C0  Source/D2Client/Game/AchievementTable.cpp
// D2R-only (achievements): AchievementTable::OnNotifyStatUpdate (its verification site, line 132): while achievements
// are available and the table is registered, a stat update (args: unit, stat, value; the stat asserted in range at
// line 137) of the local player's own unit goes to NotifyStatUpdate (inlined, verification at line 227): for the
// player, stat 12 (level) reports progress 12 (and 0x15 when the client flag at +0x65C bit 2 is set) through
// 0x1400A1930, stat 14 reports 4 and 5 with the value through 0x1400A0920; for a monster in mode 0 (death), 1, 2 and 3
// by one, then 0x1400A13D0 with the monster.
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
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2UnitStrc;

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x65C];
    unsigned short wFlags65C;                        // +0x65C
};

struct D2StatUpdateArgsStrc
{
    D2UnitStrc* pUnit;                               // +0x00
    int nStat;                                       // +0x08
    int nValue;                                      // +0x0C
};

int sub_00000001409EDDB0();   // 0x00000001409EDDB0
bool sub_0000000140077DA0();   // 0x0000000140077DA0
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
void sub_00000001400A0920(int nPlayerId, unsigned char nAchievement, int nValue);   // 0x00000001400A0920
void sub_00000001400A1930(int nPlayerId, unsigned char nValue, int nParam);   // 0x00000001400A1930
void sub_00000001400A13D0(int nPlayerId, D2UnitStrc* pMonster);   // 0x00000001400A13D0

extern bool g_0000000142A269E8;   // 0x0000000142A269E8
extern bool g_0000000142A269E9;   // 0x0000000142A269E9

// The client flag bit 2 as a bool (0x140080110 is an out-of-line int copy in another unit); the bool return keeps
// the original's byte load, shift and test.
inline bool CLIENT_IsFlag65CBit2Set()
{
    return (sub_0000000140076010_GetClientGlobals()->wFlags65C >> 2) & 1;
}

inline bool ACHIEVEMENTS_IsAvailable()
{
    return sub_00000001409EDDB0() && !sub_0000000140077DA0() && g_0000000142A269E9;
}

inline void ACHIEVEMENTS_NotifyStatUpdate(int nPlayerId, D2UnitStrc* pUnit, int nStat, int nValue)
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
#line 227 "D2Client\\src\\Game\\AchievementTable.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Achievement table hasn't been registered. Cannot NotifyStatUpdate.\"", "Verification Failed", "BC_VERIFY: s_IsRegistered" };
            return D2_ReportAssertMessage(&site, "Achievement table hasn't been registered. Cannot NotifyStatUpdate.");
        }();
    }
    else if (pUnit)
    {
        if (UNITS_GetUnitType(pUnit) == 0)
        {
            switch (nStat)
            {
            case 12:
            {
                const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
                sub_00000001400A1930(nPlayerId, 12, nLevel);
                if (CLIENT_IsFlag65CBit2Set())
                {
                    sub_00000001400A1930(nPlayerId, 0x15, nLevel);
                }
                break;
            }
            case 14:
                sub_00000001400A0920(nPlayerId, 4, nValue);
                sub_00000001400A0920(nPlayerId, 5, nValue);
                break;
            }
        }
        else if (UNITS_GetUnitType(pUnit) == 1 && UNITS_GetUnitMode(pUnit) == 0)
        {
            sub_00000001400A0920(nPlayerId, 1, 1);
            sub_00000001400A0920(nPlayerId, 2, 1);
            sub_00000001400A0920(nPlayerId, 3, 1);
            sub_00000001400A13D0(nPlayerId, pUnit);
        }
    }

    if (bBreak)
    {
        __debugbreak();
    }
}

// 0x00000001400A11C0
void sub_00000001400A11C0_OnNotifyStatUpdate(const D2StatUpdateArgsStrc& tArgs)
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
#line 132 "D2Client\\src\\Game\\AchievementTable.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Achievement table hasn't been registered. Cannot process OnNotifyStatUpdate.\"", "Verification Failed", "BC_VERIFY: s_IsRegistered" };
            return D2_ReportAssertMessage(&site, "Achievement table hasn't been registered. Cannot process OnNotifyStatUpdate.");
        }();
    }
    else
    {
        if (!(tArgs.nStat > -1 && tArgs.nStat < 0x170))
        {
            if ([](...) -> bool
            {
#line 137 "D2Client\\src\\Game\\AchievementTable.cpp"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: args.stat > STATS_NONE && args.stat < NUM_STATS" };
                return D2_ReportDetailedAssert(&site);
            }())
                __debugbreak();
        }

        const int nPlayerId = sub_000000014008B2D0();
        D2UnitStrc* pPlayer = sub_000000014009A480(nPlayerId);
#line 140 "D2Client\\src\\Game\\AchievementTable.cpp"
        if (pPlayer && UNITS_GetUnitId(tArgs.pUnit, __FILE__, __LINE__) == UNITS_GetUnitId(pPlayer, __FILE__, __LINE__))
        {
            ACHIEVEMENTS_NotifyStatUpdate(nPlayerId, tArgs.pUnit, tArgs.nStat, tArgs.nValue);
        }
    }

    if (bBreak)
    {
        __debugbreak();
    }
}
