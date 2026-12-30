#include "D2Assert.h"

struct Game
{
    char pad000[0x170];
    unsigned int nFrame;                    // 0x170
};
struct DynamicPath_1402F3FD0
{
    char pad000[0x381];
    bool bPending;                          // 0x381
};
struct SkillsTxt_1402F2770
{
    char pad00[0x24];
    unsigned char flags[4];                 // 0x24
};
struct Skill_1402F2770
{
    SkillsTxt_1402F2770* pRecord;           // 0x00
};
struct SkillList_1402F2770
{
    char pad00[0x18];
    Skill_1402F2770* pUsed;                 // 0x18
};
struct Unit
{
    int type;                               // 0x00
    char pad04[0x08];
    int nMode;                              // 0x0C
    char pad10[0x28];
    DynamicPath_1402F3FD0* pDynamicPath;    // 0x38
    char pad40[0xC0];
    SkillList_1402F2770* pSkills;           // 0x100
};
int sub_00000001402F25E0(Game* pGame, Unit* pUnit, void* p3, int p4, unsigned short* pFirst, unsigned short* pSecond);   // 0x00000001402F25E0
void sub_00000001402F0D70(Unit* pUnit, DynamicPath_1402F3FD0* pDynamicPath);   // 0x00000001402F0D70
struct Unit_140281A90;
int sub_0000000140281A90(Unit_140281A90* pUnit, int nX, int nY);   // 0x0000000140281A90
int sub_0000000140334450(Game* game, Unit* unit, int nArg3, int nArg4, int nArg5);   // 0x0000000140334450
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0

// What to do for a mode of a player.
struct PlayerMode_1402F2770
{
    void (*pfnStart)(Game* pGame, Unit* pUnit, int nMode, int nX, int nY);    // 0x00
    void* pfn08;                            // 0x08
    void* pfn10;                            // 0x10
};
extern PlayerMode_1402F2770 g_0000000141572470[];   // 0x0000000141572470

// Whether the unit is in the middle of an attack or a cast.
inline bool IsAttacking(Unit* pUnit)
{
    switch (pUnit->nMode)
    {
    case 13:
        if (!pUnit->pSkills || !pUnit->pSkills->pUsed || !pUnit->pSkills->pUsed->pRecord)
            return false;
        return (pUnit->pSkills->pUsed->pRecord->flags[0] & 0x10) != 0;
    case 4:
    case 9:
    case 19:
        return true;
    }
    return false;
}
inline bool IsWalking(Unit* p) { switch (p->nMode) { case 2: case 3: case 6: return true; default: return false; } }
inline int CheckMove(Unit* pUnit, int nX, int nY)
{
    if (IsWalking(pUnit))
        return 0;
    return sub_0000000140281A90(reinterpret_cast<Unit_140281A90*>(pUnit), nX, nY) <= 0;
}
inline int StartMode(Game* pGame, Unit* pUnit, int nMode, int nX, int nY)
{
    D2_ASSERT(pGame);
    const int nError = sub_0000000140334450(pGame, pUnit, nMode, 0, 0);
    if (nError)
        return nError;
    if (IsAttacking(pUnit))
        STATLIST_SetUnitStat(pUnit, 183, pGame->nFrame, 0);
    g_0000000141572470[nMode].pfnStart(pGame, pUnit, nMode, nX, nY);
    return 0;
}

// Checks a move the client asks for, starts it and, when the unit's path was pending, finishes it. Returns the error.
// 0x00000001402F2770
int sub_00000001402F2770(Game* pGame, Unit* pUnit, int nMode, void* p4, int nArg5)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type != 5);
    DynamicPath_1402F3FD0* pDynamicPath = pUnit->pDynamicPath;
    unsigned short nX;
    unsigned short nY;
    int nError = sub_00000001402F25E0(pGame, pUnit, p4, nArg5, &nX, &nY);
    if (!nError)
    {
        const int nToY = nY;
        const int nToX = nX;
        nError = CheckMove(pUnit, nToX, nToY);
        if (!nError)
        {
            const bool bPending = pDynamicPath->bPending;
            nError = StartMode(pGame, pUnit, nMode, nToX, nToY);
            if (!nError && bPending)
                sub_00000001402F0D70(pUnit, pDynamicPath);
        }
    }
    return nError;
}
