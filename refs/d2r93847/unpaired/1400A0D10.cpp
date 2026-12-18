// 0x00000001400A0D10  Source/D2Client/Game/AchievementTable.cpp
// D2R-only (achievements): NotifyQuestComplete: while achievements are available (registered verified at line
// 302), counts the 27 tracked quests (a constant list) that are complete (0x14016BD20 status 1) or in progress on
// the given difficulty (status 0, the quest record's +3 byte from 0x1401CCEE0), and sets achievement stat 0x27 to
// the count (SetProgress, line 121).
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

struct D2QuestInfoStrc
{
    char _unk0x000[0x134];
    int nStatus;                                     // +0x134
    char _unk0x138[0x8];
};

struct D2QuestRecordStrc
{
    char _unk0x00[0x3];
    unsigned char nDifficulty;                       // +0x03
};

void sub_000000014016BD20(int nQuestId, D2QuestInfoStrc* pInfo);   // 0x000000014016BD20
const D2QuestRecordStrc* sub_00000001401CCEE0(int nQuestId);   // 0x00000001401CCEE0

int sub_00000001409EDDB0();   // 0x00000001409EDDB0
bool sub_0000000140077DA0();   // 0x0000000140077DA0
void sub_00000001409FCD10(int nUnitId, unsigned char nStat, unsigned long long nValue);   // 0x00000001409FCD10

extern bool g_0000000142A269E8;   // 0x0000000142A269E8
extern bool g_0000000142A269E9;   // 0x0000000142A269E9

inline bool ACHIEVEMENTS_IsAvailable()
{
    return sub_00000001409EDDB0() && !sub_0000000140077DA0() && g_0000000142A269E9;
}

// 0x00000001400A0D10
void sub_00000001400A0D10(int nPlayer, unsigned char nDifficulty)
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
#line 302 "D2Client\\src\\Game\\AchievementTable.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Achievement table hasn't been registered. Cannot NotifyQuestComplete.\"", "Verification Failed", "BC_VERIFY: s_IsRegistered" };
            return D2_ReportAssertMessage(&site, "Achievement table hasn't been registered. Cannot NotifyQuestComplete.");
        }();
    }
    else
    {
        const int aQuests[] = { 1, 2, 3, 4, 5, 6, 9, 10, 11, 12, 13, 14, 17, 18, 19, 20, 21, 22, 25, 26, 27, 35, 36, 37, 38, 39, 40 };
        unsigned int nCount = 0;
        for (int i = 0; i < 27; ++i)
        {
            D2QuestInfoStrc tInfo;
            sub_000000014016BD20(aQuests[i], &tInfo);
            const D2QuestRecordStrc* pRecord = sub_00000001401CCEE0(aQuests[i]);
            if (tInfo.nStatus == 1 || (tInfo.nStatus == 0 && pRecord->nDifficulty == nDifficulty))
            {
                ++nCount;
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
            sub_00000001409FCD10(nPlayer, 0x27, nCount);
        }
    }

    if (bBreak)
    {
        __debugbreak();
    }
}
