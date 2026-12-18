// 0x0000000140409AD0  Source/D2Game/Player/PlrCheats.h
// The "mspawn" cheat handler (D2R-only): spawns a monster named (or numbered) by its first argument, as often as
// the second says (default 1), with the AI mode named by the third (one of 13 names, default 0) at the cheat
// position (0x142AA6054) or the nearest free spot (0x140418D00): modes 7 and 12 make it the player's ally
// (alignment 2, 0x1404A5800), then its AI is set (0x1404A2690) and its next AI event rescheduled 15 frames ahead.
// Usage and errors are printed through a call D2RLoader redirected. Always returns 1.
#include "D2Assert.h"

using Size = unsigned long long;

struct D2ActiveRoomStrc;
struct D2TxtLinkStrc;
struct D2AiThink11DataStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    unsigned int dwGameFrame;                        // +0x170
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x30];
    D2AiThink11DataStrc* pUnk30;                 // +0x30
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x8];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

struct D2MonStatsTxt
{
    char _unk0x000[0x1FC];
};

struct D2MonStatsVector
{
    D2MonStatsTxt* pData;
    Size nSize;

    __forceinline const D2MonStatsTxt& operator[](Size n) const
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }

    Size size() const { return nSize; }
};

struct D2DataTables
{
    char _unk0x0000[0xF58];
    D2MonStatsVector tMonStats;                      // +0xF58
    char _unk0xF68[0x8];
    D2TxtLinkStrc* pMonStatsLinker;                  // +0xF70
};

extern "C" unsigned long long __cdecl strlen(const char* szString);
#pragma intrinsic(strlen)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" char* __cdecl strtok(char* szString, const char* szDelimiters);

extern const char* const g_0000000141D14E20[13];   // 0x0000000141D14E20
extern int g_0000000142AA6054;   // 0x0000000142AA6054
extern int g_0000000142AA6058;   // 0x0000000142AA6058

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_0000000140A121F0(D2TxtLinkStrc* pLinker, const char* szCode, int nArg);   // 0x0000000140A121F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_0000000140418D00(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nCollisionMask, D2ActiveRoomStrc** ppRoom);   // 0x0000000140418D00
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags);   // 0x0000000140492CF0
void SUNIT_SetAlignment(D2UnitStrc* pUnit, unsigned char nAlignNew, int bUpdate);   // 0x000000014048E600
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_00000001404A5800(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType, int bFlag1, int bFlag2);   // 0x00000001404A5800
void sub_00000001404A2690(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiThink11DataStrc* pAiData, int nUnused);   // 0x00000001404A2690
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void sub_0000000140409B72_Unknown(D2GameStrc* pGame, const char* szMessage, int nLength, int bAppendArgs);

template <unsigned long long N>
inline unsigned long long SStrCopy(char (&szDest)[N], const char* szSource)
{
#line 101 "Storm\\Storm\\include\\SStr.inl"
    D2_ASSERT(szSource);
    const unsigned long long nLength = strlen(szSource);
    const unsigned long long nCount = nLength < N - 1 ? nLength : N - 1;
    memcpy(szDest, szSource, nCount);
    szDest[nCount] = 0;
    return nCount;
}

inline const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecordInline(unsigned char nDataSet, int nClass)
{
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nClass >= 0 && size_t(nClass) < dataTable->tMonStats.size()))
    {
        if ([](...) -> bool
        {
#line 130 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nClass >= 0 && size_t(nClass) < dataTable->monsterStats.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nClass >= 0 && size_t(nClass) < dataTable->tMonStats.size())
        return &dataTable->tMonStats[size_t(nClass)];

    return nullptr;
}

inline D2MonsterDataStrc* CMNACCESS_GetMonsterData(D2UnitStrc* pUnit)
{
#line 290 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit && UNITS_GetUnitType(pUnit) == 1);
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
#line 297 "D2Common\\include\\D2Common\\CmnAccess.h"
        D2_ASSERT(pUnit->pMonsterData);
        return pUnit->pMonsterData;
    }
    return nullptr;
}

inline D2AiThink11DataStrc* CMNACCESS_GetMonsterUnk30(D2UnitStrc* pUnit)
{
    if (!CMNACCESS_GetMonsterData(pUnit))
    {
        return nullptr;
    }
#line 302 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit->pMonsterData->pUnk30);
    return pUnit->pMonsterData->pUnk30;
}

inline short DATATBLS_GetMonsterIdFromName(unsigned char nDataSet, const char* szName)
{
    const int nId = sub_0000000140A121F0(DATATBLS_GetDataTables(nDataSet)->pMonStatsLinker, szName, 0);
    return nId >= 0 ? static_cast<short>(nId) : -1;
}

inline int PLRCHEATS_GetAiModeFromName(const char* szName)
{
    for (int i = 0; i < 13; ++i)
    {
        if (!sub_00000001412277D0(g_0000000141D14E20[i], szName))
        {
            return i;
        }
    }
    return -1;
}

// 0x0000000140409AD0
int sub_0000000140409AD0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    char szBuffer[80];
    SStrCopy(szBuffer, szArgs);
    const char* szName = strtok(szBuffer, ",");
    if (!szName)
    {
        sub_0000000140409B72_Unknown(pGame, "Usage: MSpawn=\"Monster Name\",Amount,AI", 0x26, 0);
        return 1;
    }

    int nMonsterId;
    if (static_cast<unsigned char>(szName[0] - '0') <= 9)
    {
        nMonsterId = sub_00000001412DA3A4(szName);
    }
    else
    {
        nMonsterId = DATATBLS_GetMonsterIdFromName(pGame->nDataSet, szName);
    }

    int nAmount = 1;
    const char* szAmount = strtok(nullptr, ",");
    if (szAmount)
    {
        nAmount = sub_00000001412DA3A4(szAmount);
    }

    const char* szAiMode = strtok(nullptr, ",");
    int nAiMode;
    if (!szAiMode)
    {
        nAiMode = -1;
    }
    else
    {
        nAiMode = PLRCHEATS_GetAiModeFromName(szAiMode);
    }
    const int nAi = nAiMode != -1 ? nAiMode : 0;

    for (int i = 0; i < nAmount; ++i)
    {
        D2CoordStrc tCoord;
        tCoord.nX = g_0000000142AA6054;
        tCoord.nY = g_0000000142AA6058;
        if (!DATATBLS_GetMonStatsTxtRecordInline(pGame->nDataSet, static_cast<short>(nMonsterId)))
        {
            sub_0000000140409B72_Unknown(pGame, "Error: Monster has no stats", 0x1B, 1);
            return 1;
        }

        D2ActiveRoomStrc* pRoom;
        sub_0000000140418D00(UNITS_GetRoom(pPlayer), &tCoord, 3, 0x581, &pRoom);
        if (!pRoom)
        {
            sub_0000000140409B72_Unknown(pGame, "Error: Not enough room for spawning", 0x23, 1);
            return 1;
        }

        D2UnitStrc* pMonster = SpawnMonster(pGame, pRoom, tCoord.nX, tCoord.nY, static_cast<short>(nMonsterId), 1, -1, 0);
        if (!pMonster)
        {
            sub_0000000140409B72_Unknown(pGame, "Error: Monster not created", 0x1A, 1);
            return 1;
        }

        if (nAi == 7 || nAi == 12)
        {
            SUNIT_SetAlignment(pMonster, 2, 1);
            const int nOwnerType = UNITS_GetUnitType(pPlayer);
#line 426 "D2Game\\src\\Player\\PlrCheats.h"
            const int nOwnerId = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
            sub_00000001404A5800(pGame, pMonster, nOwnerId, nOwnerType, 0, 0);
        }

        sub_00000001404A2690(pGame, pMonster, CMNACCESS_GetMonsterUnk30(pMonster), nAi);
        EVENT_DeleteEvent(pGame, pMonster, 2, 0);
        EVENT_SetEvent(pGame, pMonster, 2, pGame->dwGameFrame + 15, 0, 0, 0);
    }

    return 1;
}
