// 0x0000000140458F70  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo13_BoneWallMaker (1.14d, Source/D2Game/MISSILES/MissMode.cpp) and D2MOO
// (MIT): on each new subtile the missile raises one piece of the wall, a summon of the skill's monster owned by the
// missile's owner and linked to the unit the missile carries, until its count runs out. D2R passes the missile's
// cast id to the summon's passive stats.
#include "D2Assert.h"

struct D2DynamicPathStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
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
    void* pUnk28 = nullptr;                          // +0x28

    explicit D2SummonArgStrc(unsigned long long nFlags) : dwFlags(nFlags) {}
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szParams;
    const char* szTitle;
    const char* szMessage;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

#define D2_ASSERT_TEXT(expr, text) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: " text }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)

D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403BC280(D2UnitStrc* pMissile);   // 0x00000001403BC280
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
int sub_0000000140381810(D2DynamicPathStrc* pPath);   // 0x0000000140381810
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int D2GAME_GetSummonIdFromSkill(D2UnitStrc* pUnit, int bFromMonster, int nSkillId, int nSkillLevel, int* pSpawnMode, int* pX, int* pY);   // 0x0000000140433800
int sub_00000001402B4420(int nDataSet);   // 0x00000001402B4420
int sub_00000001403BC0A0(D2UnitStrc* pMissile);   // 0x00000001403BC0A0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014048FE80
D2UnitStrc* sub_00000001404350E0(D2GameStrc* pGame, D2SummonArgStrc* pArgs);   // 0x00000001404350E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_00000001404A5800(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerGUID, int nArg1, int nArg2, int nArg3);   // 0x00000001404A5800
void sub_00000001404A4FC0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMinion);   // 0x00000001404A4FC0
void sub_00000001404995E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUMod, int bUnique);   // 0x00000001404995E0
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_000000014055EF80(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nSkillId, int nSkillLevel, int nCastId, int nArg);   // 0x000000014055EF80
void sub_000000014034EF50(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x000000014034EF50
void sub_000000014058DAC0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg, int nType);   // 0x000000014058DAC0
void sub_00000001403BDA20(D2UnitStrc* pMissile, int nValue);   // 0x00000001403BDA20
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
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
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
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

// 0x0000000140458F70
int MISSMODE_SrvDo13_BoneWallMaker(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    if (!SUNIT_GetOwner(pGame, pMissile) || !sub_00000001403BC280(pMissile))
    {
        return 2;
    }

    if (sub_0000000140381810(sub_000000014034AE80(pMissile)))
    {
        D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
        if (!pOwner)
        {
            return 2;
        }

        const int nSkillId = sub_00000001403BC450(pMissile);
        const int nSkillLevel = sub_00000001403BB470(pMissile);
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
        if (!pSkillsTxtRecord)
        {
            return 2;
        }

        int nSpawnMode;
        const int nMonster = D2GAME_GetSummonIdFromSkill(pOwner, 0, nSkillId, nSkillLevel, &nSpawnMode, nullptr, nullptr);
        if (nMonster < 0)
        {
#line 1925 "D2Game\\src\\Missiles\\MissMode.cpp"
            D2_ASSERT_TEXT(nMonster >= 0, "nMonster >= 0");
            return 0;
        }

        unsigned char nPetType = pSkillsTxtRecord->nPetType;
#line 1932 "D2Game\\src\\Missiles\\MissMode.cpp"
        D2_ASSERT_TEXT(pSkillsTxtRecord->nPetType >= -1 && pSkillsTxtRecord->nPetType < sub_00000001402B4420(pGame->nDataSet), "ptSkill->bPetType >= -1 && ptSkill->bPetType < DataTablesGetNumPetTypes(ptGame->gameVersion)");
        if (nPetType >= sub_00000001402B4420(pGame->nDataSet))
        {
            nPetType = 0;
        }

        D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, 1, sub_00000001403BC0A0(pMissile));
        if (pTarget)
        {
            D2SummonArgStrc args(13);
            args.pOwner = pOwner;
            args.nHcIdx = nMonster;
            args.nAiSpecialState = 0;
            args.nMonMode = nSpawnMode;
            args.nX = UNITS_GetClientX(pMissile);
            args.nY = UNITS_GetClientY(pMissile);
            args.nPetType = nPetType;
            D2UnitStrc* pSummoned = sub_00000001404350E0(pGame, &args);
            if (pSummoned)
            {
#line 1954 "D2Game\\src\\Missiles\\MissMode.cpp"
                sub_00000001404A5800(pGame, pSummoned, UNITS_GetUnitId(pTarget, __FILE__, __LINE__), 1, 0, 0);
                sub_00000001404A4FC0(pGame, pTarget, pSummoned);
                sub_00000001404995E0(pGame, pSummoned, 15, 0);
                sub_000000014055EF80(pGame, pOwner, pSummoned, nSkillId, nSkillLevel, GetUnitCastId(pMissile), 0);
                sub_000000014034EF50(pSummoned, pOwner);
                sub_000000014058DAC0(pGame, pSummoned, 0, 9);
                sub_00000001403BDA20(pMissile, sub_00000001403BC280(pMissile) - 1);
            }
        }
    }

    return sub_0000000140463100(pGame, pMissile);
}
