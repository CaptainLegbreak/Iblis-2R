// iblis: std:c++17
#include "D2Assert.h"


extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x20 - 0x08];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char _unk0x28[0x70 - 0x28];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    char _unk0x08[0x10 - 0x08];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};

struct D2EventTimerStrc
{
    unsigned char nEventType;               // 0x00
    char _unk0x01[0x38 - 0x01];
    D2EventTimerStrc* pNext;                // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x28 - 0x04];
    D2SeedStrc tSeed;                       // 0x28
    char _unk0x30[0x38 - 0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x124 - 0x40];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x148 - 0x128];
    D2EventTimerStrc* pTimer;               // 0x148
};

struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned int n20;                       // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    void* p38;                              // 0x38
};

struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

void sub_0000000140298160(D2UnitStrc* pUnit, int* pMonsterId, int* pX, int* pY, int* pSpawnMode, int nChainSteps, void* pfnGetClassId);   // 0x0000000140298160
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
void sub_0000000140335020(D2GameStrc* pGame, D2EventTimerStrc* pTimer);   // 0x0000000140335020
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, unsigned int nFrame, int nCustomId, int nCustomParam, int nFlags);   // 0x0000000140336780
void sub_0000000140281150(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x0000000140281150

// The unit's style. Its body is here because link-time code generation knew which registers it leaves alone.
// 0x0000000140377340
static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline int PATH_GetXPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
            for (unsigned long long nNone = 0; nNone < 0; ++nNone) {}
    return pPath->wPosX;
}

__forceinline int PATH_GetYPosition(D2DynamicPathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->wPosY;
}

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetXPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
        {
            return PATH_GetYPosition(pUnit->pDynamicPath);
        }
        return 0;
    }
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = (unsigned long long)pSeed->nHighSeed + (unsigned long long)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->pRoom;
        }
        return nullptr;
    }
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit->dwUnitType != UNIT_TILE);
    struct W_pPath_1 { D2DynamicPathStrc* v;  long long aPad_E[1]; }; W_pPath_1 w_pPath; w_pPath.v = pUnit->pDynamicPath; D2DynamicPathStrc*& pPath = w_pPath.v;
    if (!pPath)
    {
        return nullptr;
    }
    // non-original: compared as integers, which keeps the choice a conditional move
    const unsigned long long nTarget = reinterpret_cast<unsigned long long>(pPath->pTargetUnit);
    return reinterpret_cast<D2UnitStrc*>(nTarget != reinterpret_cast<unsigned long long>(pUnit) ? nTarget : 0);
}

inline D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_140430680 t;
    t.p38 = nullptr;
    t.n20 = 0;
    t.n18 = nClassId;
    t.n1C = nMode;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.n2C = n2C;
    t.p10 = nullptr;
    t.n30 = nFlags;
    t.nX = nX;
    t.nY = nY;
    return static_cast<D2UnitStrc*>(Spawn(&t));
}

inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType)
{
    D2EventTimerStrc* o_pTimer = pUnit->pTimer;
    D2EventTimerStrc*& pTimer = o_pTimer;
    while (pTimer)
    {
        D2EventTimerStrc* pNext; pNext = pTimer->pNext;
        if (pTimer->nEventType == nEventType)
        {
            sub_0000000140335020(pGame, pTimer);
        }
            int o_nTwice1 = 0; int& nTwice = o_nTwice1; for (; nTwice < 2; ++nTwice) {}
        pTimer = pNext;
    }
}

inline void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    D2GAME_EVENTS_Delete(pGame, pUnit, 2);
    EVENT_SetEvent(pGame, pUnit, 2, nFrames + pGame->dwGameFrame, 0, 0, 0);
            for (int nOnce = 1; nOnce; --nOnce) {}
}

// Baal's tentacles: spawns two or more minions around the target, or around the caster without one.
// After Iblis-Codex's SKILLS_SrvDo140_BaalTentacle.
// 0x0000000140465E90
int SKILLS_SrvDo140_BaalTentacle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{ D2UnitStrc* c_pUnit = pUnit; D2UnitStrc*& l_pUnit = c_pUnit;
    if (!l_pUnit)
    {
        return 0;
    }

    int o_nDifficulty = sub_0000000140377340(reinterpret_cast<Defaults_140377340*>(pGame), reinterpret_cast<Unit_140377340*>(l_pUnit)).nFirst;
    int& nDifficulty = o_nDifficulty;
    int c_nMinionCount = SEED_RollRandomNumber(&l_pUnit->tSeed) % 3 + 2 + nDifficulty; int nMinionCount = c_nMinionCount;

    int nMinionSpawnMode;
    int nMinionId;
    int nMinionX;
    int nMinionY;
    sub_0000000140298160(l_pUnit, &nMinionId, &nMinionX, &nMinionY, &nMinionSpawnMode, nDifficulty, nullptr);

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, l_pUnit);
    const int nX = pTarget ? UNITS_GetXPosition(pTarget) : UNITS_GetXPosition(l_pUnit);
    const int nY = pTarget ? UNITS_GetYPosition(pTarget) : UNITS_GetYPosition(l_pUnit);

    for (int i = 0; nMinionCount > i; ++i)
    {
        nMinionX = nX + SEED_RollRandomNumber(&l_pUnit->tSeed) % 18 - 9;
        nMinionY = nY + SEED_RollRandomNumber(&l_pUnit->tSeed) % 18 - 9;
        D2ActiveRoomStrc* pRoom = sub_000000014029DA80(UNITS_GetRoom(l_pUnit), nMinionX, nMinionY);
        if (pRoom)
        {
            sub_000000014029DA80(UNITS_GetRoom(l_pUnit), nMinionX, nMinionY);
            D2UnitStrc* pMinion = D2GAME_SpawnMonster(pGame, pRoom, nMinionX, nMinionY, nMinionId, nMinionSpawnMode, -1, 0);
            if (pMinion)
            {
                pMinion->dwFlags |= 0x4020000;
                AITACTICS_Idle(pGame, pMinion, 15);
                sub_0000000140281150(pMinion, l_pUnit);
            }
        }
    }
    return 1;
}
