// 0x0000000140515640  Source/D2Game/Quests/Quests.cpp
// Adapted from Iblis-Codex QUESTS_ParseKill (1.14d, Source/D2Game/Quests/QUESTS.CPP) and D2MOO (MIT): a monster
// with quest events died. The kill is credited to the killing player, or to the player who owns the killing
// minion, and the quests hear of it; for the quest bosses and super uniques even the inactive quests do.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2QuestEventStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2SuperUniquesTxt
{
    char _unk0x00[0xC];
    int nHcIdx;                                      // +0x0C
    char _unk0x10[0x2C];
};

struct D2SuperUniquesTable
{
    D2SuperUniquesTxt* pRows;
    Size nCount;

    __forceinline const D2SuperUniquesTxt& operator[](Size n) const
    {
        if (n >= nCount)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nCount);
            }())
                __debugbreak();
        }
        return pRows[n];
    }

    Size size() const { return nCount; }
};

struct D2DataTables
{
    char _unk0x0000[0x1078];
    D2SuperUniquesTable tSuperUniques;               // +0x1078
};

struct D2GameStrc
{
    char _unk0x000[0x101];
    unsigned char nGameType;                         // +0x101
    char _unk0x102[0x4];
    unsigned char nDataSet;                          // +0x106
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    int nEvent;                                      // +0x08
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20[3];
};

D2QuestEventStrc* sub_000000014034B3C0(D2UnitStrc* pUnit);   // 0x000000014034B3C0
D2ClientStrc* CLIENTS_GetFirstClient(D2GameStrc* pGame);   // 0x0000000140484D70
D2UnitStrc* CLIENTS_GetPlayerFromClient(D2ClientStrc* pClient, int bWarn);   // 0x0000000140484C90
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void AIGENERAL_GetAiOwnerIdAndType(D2UnitStrc* pUnit, int* pId, int* pType);   // 0x00000001404A5480
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
bool sub_000000014038E870_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag);   // 0x000000014038E870
short MONSTERS_GetUniqueRecordId(D2UnitStrc* pUnit);   // 0x000000014038E3D0
// iblis: differs the caller sign-extends ax, so the record id comes back as a short here
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void sub_0000000140518EC0(D2QuestArgStrc* pArgs, bool bAllQuests);   // 0x0000000140518EC0

static __forceinline int DATATBLS_GetSuperUniqueHcIdx(unsigned char nDataSet, int nIdx)
{
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nIdx >= 0 && size_t(nIdx) < dataTable->tSuperUniques.size()))
    {
        if ([](...) -> bool
        {
#line 950 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nIdx >= 0 && size_t(nIdx) < dataTable->superUniqueTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nIdx >= 0 && size_t(nIdx) < dataTable->tSuperUniques.size())
    {
        const D2SuperUniquesTable& tTable = dataTable->tSuperUniques;
        return tTable[size_t(nIdx)].nHcIdx;
    }
    return -1;
}

// 0x0000000140515640
void QUESTS_ParseKill(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker)
{
    if (!sub_000000014034B3C0(pDefender))
    {
        return;
    }

    if (pGame->nGameType == 3 && !pAttacker)
    {
        D2ClientStrc* pClient = CLIENTS_GetFirstClient(pGame);
        if (pClient)
        {
            pAttacker = CLIENTS_GetPlayerFromClient(pClient, 0);
        }
    }

    D2QuestArgStrc pArgs;
    pArgs.pGame = pGame;
    pArgs.nEvent = 8;
    pArgs.pTarget = pDefender;
    if (pAttacker && UNITS_GetUnitType(pAttacker) == 0)
    {
        pArgs.pPlayer = pAttacker;
    }
    else
    {
        pArgs.pPlayer = nullptr;
        if (pAttacker && UNITS_GetUnitType(pAttacker) == 1)
        {
            int nOwnerType;
            int nOwnerId;
            AIGENERAL_GetAiOwnerIdAndType(pAttacker, &nOwnerId, &nOwnerType);
            if (nOwnerType == 0)
            {
                pArgs.pPlayer = SUNIT_GetServerUnit(pGame, 0, nOwnerId);
            }
        }
    }

    bool bForceActive = false;
    if (sub_000000014038E870_CheckTypeFlag(pDefender, 2))
    {
        switch (DATATBLS_GetSuperUniqueHcIdx(pGame->nDataSet, MONSTERS_GetUniqueRecordId(pDefender)))
        {
        case 26:
        case 27:
        case 29:
        case 36:
        case 37:
        case 38:
        case 39:
        case 42:
        case 43:
        case 44:
        case 45:
        case 60:
            bForceActive = true;
            break;
        }
    }

#line 665 "D2Game\\src\\Quests\\Quests.cpp"
    switch (UNITS_GetUnitClassId(pDefender, __FILE__, __LINE__))
    {
    case 242:
    case 243:
    case 391:
    case 544:
        bForceActive = true;
        break;
    }

    sub_0000000140518EC0(&pArgs, bForceActive);
}
