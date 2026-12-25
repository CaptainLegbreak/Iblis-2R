// Source/D2Game/Skills/SkillSor.cpp
// Server skill do function 20 (Iblis-Codex SKILLS_SrvDo020_StaticField): every unit in the aura range loses a
// percentage of its life, down to the difficulty's static field floor. Adapted from Iblis-Codex; D2R takes the
// difficulty from the unit's level settings and lets 0x140432C40 handle the skill first.

#include "D2Assert.h"


static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
struct D2ActiveRoomStrc;
struct D2AuraCallbackStrc;
struct D2DifficultyLevelsTxt;
struct D2GameStrc;
struct D2MonsterDataStrc;
struct D2AuraPositionStrc;
struct D2SkillsTxt;
struct D2StaticFieldCallbackArgStrc;
struct Style_140377340;
struct D2UnitStrc;
struct D2WarlockDamageContext;
struct D2WarlockDamagePayload;

typedef int (*DamageFinderCallback)(D2WarlockDamageContext* pContext, D2UnitStrc* pTarget);

struct D2GameStrc
{
    char unk0x00[0x101];
    unsigned char nField101;                // 0x101
    char unk0x102[0x2];
    unsigned char nSlot;              // 0x104
    char unk0x105[0x1];
    unsigned char nSecond;                 // 0x106
    char unk0x107[0x1];
    int nField108;                          // 0x108
};

struct D2StaticFieldCallbackArgStrc
{
    int nMinDamage;                         // 0x00
    int nDamagePct;                         // 0x04
    int nStaticFieldMin;                    // 0x08
    int nElementalLength;                   // 0x0C
    int nElementalType;                     // 0x10
};

struct D2SkillsTxt
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x70
    char unk0x74[0x10];
    int dwAuraRangeCalc;                    // 0x84
    char unk0x88[0x108];
    int dwCalc[2];                          // 0x190
    char unk0x198[0xEC];
    unsigned char nEType;                   // 0x284
};

struct D2DifficultyLevelsTxt
{
    char unk0x00[0x68];
    int dwStaticFieldMin;                   // 0x68
    char unk0x6C[0x18];
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x10
};

struct D2MonsterDataStrc
{
    char unk0x00[0x70];
    unsigned short nFlags;                  // 0x70
};

struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char nSecond, int nSkill);   // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char nSecond, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
int sub_000000014024CAB0(unsigned char nSecond, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024CAB0
struct Game;
struct Object_1401B5340;
struct Skill;
bool sub_0000000140361200(Game* pGame, Object_1401B5340* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140361200
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nRange, unsigned int dwFilter, int(*pfCallback)(D2AuraCallbackStrc*,D2UnitStrc*), void* pArgs, int nFlags, const char* szFile, int nLine);   // 0x00000001403612D0
int sub_00000001403F8800(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x00000001403F8800

struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];                          // 0x0C
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};
struct D2DataTables
{
    char unk0x00[0x14F8];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x14F8
    unsigned long long nDifficultyLevelsTxtRecordCount; // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}


#define D2_Max(a, b) ((a) > (b) ? (a) : (b))
#define D2_Min(a, b) ((a) < (b) ? (a) : (b))
__forceinline D2DataTables* GetDataTables(unsigned char nVersion)
{
            VanishingLoop(1);
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline D2DifficultyLevelsTxt* GetDifficultyRecord(unsigned char nVersion, unsigned int nDifficulty)
{
    D2DataTables* pTables = GetDataTables(nVersion);
    int nIndex = D2_Max(nDifficulty, 0);
    nIndex = D2_Min(nIndex, static_cast<int>(pTables->nDifficultyLevelsTxtRecordCount) - 1);
    return &pTables->pDifficultyLevelsTxt[nIndex];
}

__forceinline void IterateAroundUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, const int& nX, const int& nY, int nRange, unsigned int nTargetFilter, DamageFinderCallback pCallback, D2WarlockDamagePayload* pPayload, int nFlags)
{
    if (!pUnit)
        return;
    D2AuraPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = nX;
    tPosition.nY = nY;
    // the image stores neither of the last two arguments (the callee writes both slots before it reads them); what was
    // passed isn't known, 0 and 1 are what the solved callers of the same helper use
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, nTargetFilter, reinterpret_cast<int(*)(D2AuraCallbackStrc*,D2UnitStrc*)>(pCallback), reinterpret_cast<void*>(pPayload), nFlags, 0, 0);
}

__forceinline int EvaluateCalc(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel) { return sub_000000014028D240(pGame->nSecond, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nLevel); }
// 0x00000001403F8E20
int SKILLS_SrvDo020_StaticField(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{ D2GameStrc*& l_pGame = pGame; int& l_nSkillLevel = nSkillLevel;
    D2SkillsTxt* pSkillsTxtRecord = reinterpret_cast<D2SkillsTxt*>(sub_0000000140067390(l_pGame->nSecond, nSkillId));
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    Style_140377340 tSettings = GetStyle(l_pGame, pUnit);
    unsigned int nDifficulty = tSettings.nFirst;
    D2DifficultyLevelsTxt* pDifficultyLevelsTxtRecord = GetDifficultyRecord(l_pGame->nSecond, ArgCopy_E(nDifficulty));
    if (!pDifficultyLevelsTxtRecord)
    {
        return 0;
    }

    D2StaticFieldCallbackArgStrc staticField;
    const int nMin = sub_000000014028D240(l_pGame->nSecond, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwCalc[1], nSkillId, l_nSkillLevel);
    unsigned char nVer = l_pGame->nSecond;
    staticField.nMinDamage = nMin;
    staticField.nDamagePct = sub_000000014028D240(nVer, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwCalc[0], nSkillId, l_nSkillLevel);
    staticField.nStaticFieldMin = 0;
    if (tSettings.nSecond != 1)
    {
        staticField.nStaticFieldMin = pDifficultyLevelsTxtRecord->dwStaticFieldMin;
    }

    staticField.nElementalLength = sub_000000014024CAB0(l_pGame->nSecond, pUnit, nSkillId, l_nSkillLevel);
    staticField.nElementalType = pSkillsTxtRecord->nEType;

    if (!sub_0000000140361200(reinterpret_cast<Game*>(l_pGame), reinterpret_cast<Object_1401B5340*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxtRecord), nSkillId, l_nSkillLevel))
    {
        const int nAuraRange = sub_000000014028D240(l_pGame->nSecond, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, l_nSkillLevel);
        IterateAroundUnit(l_pGame, pUnit, 0, 0, nAuraRange, pSkillsTxtRecord->dwAuraFilter, reinterpret_cast<DamageFinderCallback>(sub_00000001403F8800), reinterpret_cast<D2WarlockDamagePayload*>(&staticField), 0);
    }

    return 1;
}
