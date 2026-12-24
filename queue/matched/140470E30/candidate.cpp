// Source by chat 2r-lanes0406-esk (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"
// 0x00000001405647E0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). Picks one of the pet's candidate actions (0x28 bytes each) and runs it through 0x1405D41B0:
// an action weighted INT_MAX is tried at once, INT_MIN is skipped, the others' weights (at least 1) become running
// totals and one is rolled from the unit's seed; the first forced (+0x25) or zero-cost (+0x14) action is the
// fallback when nothing else ran.

struct D2UnitStrc;
struct D2GameStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                             // +0x00
    unsigned int nHighSeed;                            // +0x04
};

struct AiPetAction
{
    unsigned char pad0000[0x10];
    int nWeight;                                       // +0x10
    int nCost;                                         // +0x14
    unsigned char pad0018[0x25 - 0x18];
    bool bFallback;                                    // +0x25
    unsigned char pad0026[0x28 - 0x26];
};

struct AiPetActionList
{
    AiPetAction* pData;                                // +0x00
    unsigned long long nCount;                         // +0x08

    AiPetAction* begin() { return pData; }
    AiPetAction* end() { return pData + nCount; }
};

struct D2UnitStrc {char prefix[0x28];D2SeedStrc seed;};
// Actual seed prefix independently proved by submitted4BFBA0.
inline D2SeedStrc* SeedFor(D2UnitStrc* unit){D2_ASSERT(unit);return &unit->seed;}
bool RunAction(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg1, void* pArg2, AiPetAction* pAction);   // 0x0000000140470C20

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// Inferred ordinary query boundary; selection is pure and execution remains in caller.
inline AiPetAction* FindWeighted(AiPetActionList* actions,int roll){for(auto p=actions->begin();p!=actions->end();++p){int weight=p->nWeight;if(weight!=(-2147483647-1)&&weight!=2147483647&&roll<=weight)return p;}return nullptr;}
// 0x0000000140470E30
bool sub_0000000140470E30_PickAction(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg1, void* pArg2, AiPetActionList* pActions)
{
    AiPetAction* pFallback = nullptr;
    int nTotal = 0;
    for (AiPetAction* pAction = pActions->begin(); pAction != pActions->end(); ++pAction)
    {
        const int nWeight = pAction->nWeight;
        if (nWeight == (-2147483647 - 1))
        {
            continue;
        }

        if (nWeight == 2147483647)
        {
            if (RunAction(pGame, pUnit, pArg1, pArg2, pAction))
            {
                return true;
            }
            continue;
        }

        nTotal += nWeight > 1 ? nWeight : 1;
        pAction->nWeight = nTotal;
        if (pAction->bFallback || !pFallback && !pAction->nCost)
        {
            pFallback = pAction;
        }
    }

    if (nTotal > 0)
    {
        const int nRoll = SEED_RollLimitedRandomNumber(SeedFor(pUnit), nTotal);
        AiPetAction* selected=FindWeighted(pActions,nRoll);
        if(selected&&RunAction(pGame,pUnit,pArg1,pArg2,selected))return true;
    }

    if (pFallback && RunAction(pGame, pUnit, pArg1, pArg2, pFallback))
    {
        return true;
    }

    return false;
}
