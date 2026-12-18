// 0x00000001403AEDE0  Source/D2Common/Monsters/Monsters.cpp
// Adapted from Iblis-Codex MONSTERS_GetMonsterIdForLevel (1.14d 0x0063EC70): returns the monster of the same base
// class that the room's level spawns, else walks the class chain up while the next monster's level fits the level's
// monster level + 1. D2R takes the data-table set, reads the base id through CmnAccess.h's checked getter (line
// 855) and the chain records through its monsterStats getter (line 130, blz::vector).
#include "D2Assert.h"

struct D2ActiveRoomStrc;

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

struct D2LevelsTxt
{
    char _unk0x00[0x1E];
    short wMonLvlEx[3];                              // +0x1E
    char _unk0x24[0x17];
    unsigned char nNumNormalMonsters;                // +0x3B
    char _unk0x3C[0x2];
    short wNormalMonsters[25];                       // +0x3E
};

struct D2MonStatsTxt
{
    char _unk0x000[0x32];
    short nBaseId;                                   // +0x32
    short nNextInClass;                              // +0x34
    char _unk0x036[0xC6];
    short nLevel[3];                                 // +0xFC
    char _unk0x102[0xFA];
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
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataFlag, int nLevelId);   // 0x000000014032C4A0
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
int DATATBLS_GetMonsterChainInfo(unsigned char nDataSet, int nId, int* pMaxChainId, int* pChainId);   // 0x0000000140396C30
// iblis: differs this caller passes the set as a byte (movzx ecx, r12b)

inline int MONSTERS_GetBaseIdFromMonsterId(unsigned char nDataSet, int nMonsterId)
{
    const D2MonStatsTxt* ptStats = DATATBLS_GetMonStatsTxtRecord(nDataSet, nMonsterId);
    if (!ptStats)
    {
        if ([](...) -> bool
        {
#line 855 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptStats" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (ptStats)
    {
        return ptStats->nBaseId;
    }

    return nMonsterId;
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

// 0x00000001403AEDE0
int sub_00000001403AEDE0(unsigned char nDataSet, D2ActiveRoomStrc* pRoom, int nMonsterId)
{
    const D2LevelsTxt* pLevelsTxtRecord = DATATBLS_GetLevelsTxtRecord(nDataSet, DUNGEON_GetLevelIdFromRoom(pRoom));
    if (!pLevelsTxtRecord->nNumNormalMonsters)
    {
        return nMonsterId;
    }

    const int nClassId = MONSTERS_GetBaseIdFromMonsterId(nDataSet, nMonsterId);
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, nClassId);
    if (!pMonStatsTxtRecord)
    {
        return nMonsterId;
    }

    for (int i = 0; i < pLevelsTxtRecord->nNumNormalMonsters; ++i)
    {
        const int nMonster = pLevelsTxtRecord->wNormalMonsters[i];
        if (MONSTERS_GetBaseIdFromMonsterId(nDataSet, nMonster) == nClassId)
        {
            return nMonster;
        }
    }

    int nNextInClass = pMonStatsTxtRecord->nNextInClass;
    int nMonstersInChain;
    DATATBLS_GetMonsterChainInfo(nDataSet, nMonsterId, &nMonstersInChain, nullptr);

    for (int i = 0; i < nMonstersInChain; ++i)
    {
        if (nNextInClass < 0)
        {
            break;
        }

        pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecordInline(nDataSet, nNextInClass);
        if (!pMonStatsTxtRecord)
        {
            break;
        }

        if (pMonStatsTxtRecord->nLevel[0] > pLevelsTxtRecord->wMonLvlEx[0] + 1)
        {
            return nMonsterId;
        }

        nMonsterId = nNextInClass;
        nNextInClass = pMonStatsTxtRecord->nNextInClass;
    }

    return nMonsterId;
}
