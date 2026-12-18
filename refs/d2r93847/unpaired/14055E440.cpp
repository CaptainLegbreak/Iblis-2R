// 0x000000014055E440  Source/D2Game/Skills/SkillNec.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex SKILLS_SrvDo031_RaiseSkeleton_Mage (1.14d, Source/D2Game/SKILLS/SkillNec.cpp) and D2MOO
// (MIT), after the verified D2R summons: raises a skeleton from the targeted corpse at its position; the corpse is
// removed. D2R asserts the summon id and pet type, picks the raised skeleton's look from the corpse monster's row in
// a D2R table (DT+0x1408, 12-byte rows, byte +0xA) and passes the cast id along.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2SkillsTxt
{
    char _unk0x00[0x112];
    char nPetType;                                   // +0x112
    char _unk0x113[0x1];
    unsigned int dwPetMax;                           // +0x114
};

struct D2MonStatsTxt
{
    char _unk0x00[0x50];
    short nCorpseRow;                                // +0x50
};

struct D2CorpseTxt
{
    char _unk0x00[0xA];
    unsigned char nType;                             // +0x0A
    char _unk0x0B[0x1];
};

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

template<class Row> struct TxtVector
{
    const Row* pData;                                // +0x00
    Size nSize;                                      // +0x08

    __forceinline const Row& operator[](Size n) const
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
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x1408];
    TxtVector<D2CorpseTxt> tCorpses;                 // +0x1408
};

struct D2SummonArgStrc
{
    unsigned long long dwFlags = 0;                  // +0x00
    D2UnitStrc* pOwner = nullptr;                    // +0x08
    short nHcIdx = 0;                                // +0x10
    short nUnk12 = 0;                                // +0x12
    int nAiSpecialState = 0;                         // +0x14
    int nMonMode = 0;                                // +0x18
    int nX = 0;                                      // +0x1C
    int nY = 0;                                      // +0x20
    int nPetType = 0;                                // +0x24
    int nPetMax = 0;                                 // +0x28
    int nUnk2C = 0;                                  // +0x2C

    explicit D2SummonArgStrc(unsigned long long nFlags) : dwFlags(nFlags) {}
};

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int sub_000000014033A9A0(D2UnitStrc*, int);   // 0x000000014033A9A0
void sub_000000014055EDB0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014055EDB0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
int sub_00000001402B4420(int nDataSet);   // 0x00000001402B4420
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nMonsterId);   // 0x00000001400976E0
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_00000001404371E0(D2UnitStrc*);   // 0x00000001404371E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_00000001402EF4D0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001402EF4D0
void sub_000000014048FAA0_RemoveAndFreeUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FAA0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2UnitStrc* sub_00000001404350E0(D2GameStrc* pGame, D2SummonArgStrc* pArgs);   // 0x00000001404350E0
void sub_000000014055FB50(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nLevel, int nSkillLevel);   // 0x000000014055FB50
void sub_000000014055A5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nCorpseType, int nSkillId, int nSkillLevel);   // 0x000000014055A5D0
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void sub_000000014055EF80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nCastId, int nArg);   // 0x000000014055EF80
void sub_000000014055EC60(D2UnitStrc* pCaster, D2UnitStrc* pUnit);   // 0x000000014055EC60
int sub_000000014034B8B0(D2UnitStrc* pUnit);   // 0x000000014034B8B0
void sub_000000014058D950(D2GameStrc* pGame, D2UnitStrc* pPet, int nArg, int nNodeIndex);   // 0x000000014058D950

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

inline const D2CorpseTxt* DATATBLS_GetCorpseTxtRecord(unsigned char nDataSet, short nRow)
{
    const D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nDataSet);
#line 1913 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nRow >= 0 && static_cast<Size>(nRow) < pTables->tCorpses.nSize);
    if (nRow < 0 || static_cast<Size>(nRow) >= pTables->tCorpses.nSize)
    {
        return pTables->tCorpses.pData;
    }

    const TxtVector<D2CorpseTxt>& tCorpses = pTables->tCorpses;
    return &tCorpses[nRow];
}

// 0x000000014055E440
int SKILLS_SrvDo031_RaiseSkeleton_Mage(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget || !sub_000000014033A9A0(pTarget, 0))
    {
        return 0;
    }

    sub_000000014055EDB0(pGame, pUnit, nSkillId, nSkillLevel);

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nSpawnMode;
    const int nMonsterId = D2GAME_GetSummonIdFromSkill(pUnit, 0, nSkillId, nSkillLevel, &nSpawnMode, nullptr, nullptr);
    if (nMonsterId < 0)
    {
#line 1623 "D2Game\\src\\Skills\\SkillNec.cpp"
        D2_ASSERT(nMonsterId >= 0);
        return 0;
    }

    const int nPetType = pSkillsTxtRecord->nPetType;
    if (nPetType < 0 || nPetType >= sub_00000001402B4420(pGame->nDataSet))
    {
        return 0;
    }

#line 1634 "D2Game\\src\\Skills\\SkillNec.cpp"
    D2_ASSERT(pSkillsTxtRecord->nPetType >= 0 && pSkillsTxtRecord->nPetType < sub_00000001402B4420(pGame->nDataSet));
    unsigned char nCheckedPetType = pSkillsTxtRecord->nPetType;
    if (nCheckedPetType >= sub_00000001402B4420(pGame->nDataSet))
    {
        nCheckedPetType = 0;
    }

    const int nX = UNITS_GetClientX(pTarget);
    const int nY = UNITS_GetClientY(pTarget);

#line 1643 "D2Game\\src\\Skills\\SkillNec.cpp"
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__));
    const int nCorpseType = DATATBLS_GetCorpseTxtRecord(pGame->nDataSet, pMonStatsTxtRecord->nCorpseRow)->nType;
    if (UNITS_GetUnitType(pTarget) == 1)
    {
        sub_00000001404371E0(pTarget);
    }

#line 1653 "D2Game\\src\\Skills\\SkillNec.cpp"
    const int nUnitId = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    const int nUnitType = UNITS_GetUnitType(pTarget);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pTarget);
    sub_00000001402EF4D0(pRoom, nUnitType, nUnitId);
    sub_000000014048FAA0_RemoveAndFreeUnit(pGame, pTarget);

    D2SummonArgStrc summonArg(1);
    summonArg.nHcIdx = nMonsterId;
    summonArg.nMonMode = nSpawnMode;
    summonArg.nX = nX;
    summonArg.nY = nY;
    summonArg.nPetType = nPetType;
    summonArg.pOwner = pUnit;
    summonArg.nAiSpecialState = 0;
    summonArg.nPetMax = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwPetMax, nSkillId, nSkillLevel);

    D2UnitStrc* pPet = sub_00000001404350E0(pGame, &summonArg);
    if (!pPet)
    {
        return 0;
    }

    sub_000000014055FB50(pGame, pUnit, pPet, 0, nSkillLevel);
    sub_000000014055A5D0(pGame, pUnit, pPet, nCorpseType, nSkillId, nSkillLevel);
    sub_000000014055EF80(pGame, pUnit, pPet, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0);
    sub_000000014055EC60(pUnit, pPet);
    sub_000000014058D950(pGame, pPet, 0, sub_000000014034B8B0(pUnit));
    return 1;
}
