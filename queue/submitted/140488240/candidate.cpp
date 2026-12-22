#include "D2Assert.h"

struct Game
{
    char pad000[0x170];
    int frame;                              // 0x170
};
struct Seed_140488240
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};
struct Unit
{
    char pad00[0x28];
    Seed_140488240 pSeed;                   // 0x28
};
struct D2UnitStrc;
struct SlotState_1403E5120;
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    Unit* target;                           // 0x10
    int x;                                  // 0x18
    int y;                                  // 0x1C
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};

void sub_000000014042C5B0(Game* game, Unit* unit, int delay);   // 0x14042C5B0
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
struct D2GameStrc;
void sub_00000001403E4A40(D2GameStrc*, ModeChange*, int); // 0x00000001403E4A40
int UseSkill(Game*,Unit*,unsigned char,int,Unit*,int,int,unsigned char); // 0x14042C430

struct AiParam_140488240
{
    char pad00[0x44];
    int nUntilFrame;                        // 0x44
};
struct AiSkills_140488240
{
    char pad000[0x1C4];
    short nSkill;                           // 0x1C4
    char pad1C6[0x1D4 - 0x1C6];
    unsigned char nSkillMode;               // 0x1D4
};
struct AiTick_140488240
{
    AiParam_140488240* pParam;              // 0x00
    char pad08[8];
    Unit* pTarget;                          // 0x10
    char pad18[8];
    int nDistance;                          // 0x20
    char pad24[4];
    AiSkills_140488240* pSkills;            // 0x28
};

static __forceinline int RollPercent_140488240(Seed_140488240* pSeed)
{
    unsigned long long nNext = (unsigned long long)pSeed->nLow * 0x6AC690C5 + pSeed->nHigh;
    pSeed->nLow = (unsigned int)nNext;
    pSeed->nHigh = (unsigned int)(nNext >> 32);
    return (int)((unsigned int)nNext % 100);
}

// Monster AI step: before its wake frame the monster goes back to its idle mode; otherwise, with a target within
// 25 and a 60%% roll, it uses its skill on the target; else it waits 10 frames.
// 0x0000000140488240
void sub_0000000140488240(Game* pGame, Unit* pUnit, AiTick_140488240* pTick)
{
    AiSkills_140488240* pSkills = pTick->pSkills;
    if (pTick->pParam->nUntilFrame < pGame->frame)
    {
        ModeChange tChange;
        sub_00000001403E5120((D2UnitStrc*)pUnit, 0, (SlotState_1403E5120*)&tChange);
        tChange.x = 0;
        tChange.y = 0;
        sub_00000001403E4A40((D2GameStrc*)pGame, &tChange, 1);
        return;
    }
    Unit* pTarget = pTick->pTarget;
    if (pTarget)
    {
        D2_ASSERT(pUnit);
        if (pTick->nDistance < 25 && RollPercent_140488240(&pUnit->pSeed) < 60)
        {
            UseSkill(pGame, pUnit, pSkills->nSkillMode, pSkills->nSkill, pTarget, 0, 0, 0);
            return;
        }
    }
    sub_000000014042C5B0(pGame, pUnit, 10);
}
