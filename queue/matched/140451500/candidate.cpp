#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2MissileDataStrc
{
    char unk0x00[0x14];
    float flCurrentFrame;                           // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    union
    {
        D2MonsterDataStrc* pMonsterData;    // 0x010
        D2MissileDataStrc* pMissileData;    // 0x010
    };
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1160];
    int nMissilesTxtRecordCount;            // 0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Record_1401B7560
{
    char unk0x00[0x68];
    short wSrvMissile[3];                   // 0x68
    char unk0x6E[0x32];
    short nState;                     // 0xA0
    char unk0xA2[0xF6];
    int nCalc0x198;                         // 0x198
};
struct MissileParams
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char unk0x48[0x20];
    int nCastId;                            // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char unk0x78[0x20];
};
struct Object_1402019A0;
extern "C" float __cdecl ceilf(float fValue);   // 0x00000001415A72F8
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_0000000140296100(unsigned char nVersion, Object_1402019A0* pUnit, int nSkillId, int nSkillLevel, const short* pValues, int nCount);   // 0x0000000140296100
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
struct Unit_1402CAF80;
int sub_00000001402CAF80(Unit_1402CAF80* pUnit, int nX, int nY);   // 0x00000001402CAF80
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
struct StatList;
void sub_00000001403AEDB0(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x00000001403AEDB0
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
int sub_00000001403B65F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x00000001403B65F0
struct D2MissileStrc;
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790

// The callable that 0x1402967B0 takes: here a lambda that holds a reference to the game (its copy is 0x140459C60).
extern void* const g_0000000141733ED0[];   // 0x0000000141733ED0
struct GameFunction
{
    void* const* pVTable;                   // 0x00
    D2GameStrc** ppGame;                    // 0x08
    void* pUnused[3];                       // 0x10

    GameFunction(D2GameStrc*& pGame)
    {
        ppGame = &pGame;
        pVTable = g_0000000141733ED0;
    }
};
typedef void (*StateRemoveCallback)(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);
bool sub_00000001402967B0(D2UnitStrc* pUnit, D2UnitStrc* pMissile, int nValue, int nState, int nFrame, int nExpireFrame, StateRemoveCallback pfRemove, GameFunction* pFunction);   // 0x00000001402967B0

inline void SUNIT_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= nFlag;
}

inline int SKILLS_GetSrvMissile(unsigned char nVersion, D2UnitStrc* pUnit, Record_1401B7560* pSkillsTxt, int nSkillId, int nSkillLevel)
{
    return sub_0000000140296100(nVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nSkillId, nSkillLevel, pSkillsTxt->wSrvMissile, 3);
}

// The body of 0x00000001403AF9F0, which the link inlined here.
inline D2UnitStrc* D2GAME_CreateMissile(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nMissileId, int nX, int nY)
{
    if (!pUnit)
        return nullptr;
    if (!nX && !nY)
    {
        sub_00000001403B4750(pGame, pUnit, &nX, &nY);
        if (!nX && !nY)
            return nullptr;
    }
    const int nTargetX = nX;
    const int nTargetY = nY;
    if (static_cast<unsigned int>(sub_00000001402CAF80(reinterpret_cast<Unit_1402CAF80*>(pUnit), nTargetX, nTargetY)) > 100)
        return nullptr;
    MissileParams tParams = {};
    tParams.dwFlags = 1;
    tParams.pOwner = pUnit;
    tParams.nCastId = nCastId;
    tParams.nX = nTargetX;
    tParams.nY = nTargetY;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissileId;
    return Create(pGame, reinterpret_cast<D2MissileStrc*>(&tParams));
}

inline int MISSILES_GetFrames(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType != 3 || !pMissile->pMissileData)
        return 0;
    return static_cast<int>(ceilf(pMissile->pMissileData->flCurrentFrame / 40.0f));
}

// Puts the skill's missile on the target place, within 100 of the user, and gives the user the skill's state for as long as the
// missile lasts.
// 0x0000000140451500
int sub_0000000140451500(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    const int nMissileId = SKILLS_GetSrvMissile(pGame->nItemsTxtVersion, pUnit, pSkillsTxt, nSkillId, nSkillLevel);
    if (nMissileId < 0 || nMissileId >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMissilesTxtRecordCount)
        return 0;
    SUNIT_SetFlagEx(pUnit, 0x40);
    if (!sub_00000001403B65F0(pGame, pUnit, nMissileId))
        return 0;
    if (!pUnit)
        return 0;
    const int nCastId = pUnit->dwOwnerGUID;
    D2UnitStrc* pMissile = D2GAME_CreateMissile(pGame, pUnit, nSkillId, nSkillLevel, nCastId, nMissileId, 0, 0);
    if (!pMissile)
        return 0;
    const int nValue = sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pSkillsTxt->nCalc0x198, nSkillId, nSkillLevel);
    const int nFrames = MISSILES_GetFrames(pMissile);
    const int nFrame = pGame->dwGameFrame;
    const int nExpireFrame = nFrame + nFrames;
    if (sub_00000001402967B0(pUnit, pMissile, nValue, pSkillsTxt->nState, nFrame, nExpireFrame, reinterpret_cast<void(*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*)>(sub_00000001403AEDB0), &GameFunction(pGame)))
        Event(pGame, pUnit, 12, nExpireFrame, nullptr, 0, 0, 0);
    return 1;
}
