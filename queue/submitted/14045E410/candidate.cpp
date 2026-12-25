#include "D2Assert.h"
#include <cstring>
struct D2GameStrc;
struct D2UnitStrc;
struct SlotState_14038CB80{int nSlot,nValue;D2UnitStrc* pUnit;D2UnitStrc* pTarget;void* payload;unsigned long long state20,state28;};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, SlotState_14038CB80* pChange, int nFlag);   // 0x000000014038C4A0
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct Seed{unsigned low,high;};
inline unsigned Roll(D2UnitStrc*unit){auto seed=reinterpret_cast<Seed*>(reinterpret_cast<char*>(unit)+0x28);auto next=static_cast<unsigned long long>(seed->low)*0x6AC690C5ull+seed->high;seed->low=static_cast<unsigned>(next);seed->high=static_cast<unsigned>(next>>32);return static_cast<unsigned>(next);}

struct MonStats_14045E410
{
    char pad000[0x90];
    short aAttackChance[3];                 // 0x90
    short aDelay[3];                        // 0x96
};
struct AiTick_14045E410
{
    char pad000[0x10];
    D2UnitStrc* pTarget;                    // 0x10
    char pad018[0x24 - 0x18];
    int bCombat;                            // 0x24
    MonStats_14045E410* pMonStats;               // 0x28
    char pad030[0x38 - 0x30];
    unsigned char nDifficulty;              // 0x38
};

// In combat the monster attacks its target by chance, else waits; out of combat it waits 40 frames.
// 0x000000014045E410
void sub_000000014045E410(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTick_14045E410* pTick)
{
    D2UnitStrc* pTarget = pTick->pTarget;
    D2_ASSERT(pUnit);
    int bCombat = pTick->bCombat;
    MonStats_14045E410* pMonStats = pTick->pMonStats;
    unsigned long long nDifficulty = pTick->nDifficulty;
        if (pTick->bCombat)
    {
        if (static_cast<int>(Roll(pUnit) % 100) < pMonStats->aAttackChance[nDifficulty])
        {
            SlotState_14038CB80 tState;
            sub_000000014038CB80(pUnit, 4, &tState);
            tState.pTarget = pTarget;
            D2GAME_ModeChange(pGame, &tState, 1);
        }
        else
            sub_00000001403D47E0(pGame, pUnit, pMonStats->aDelay[nDifficulty]);
    }
    else
        sub_00000001403D47E0(pGame, pUnit, 40);
}
