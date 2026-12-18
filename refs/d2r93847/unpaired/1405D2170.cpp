// 0x00000001405D2170  D2Game\src\Ai\AiPet.cpp
// D2R-only (pet AI). The body of a callback (its closure passed by pointer): when enabled, resets the pet
// monster's AI target (0x1405449A0), aims it at the given target (kind 1 for a player, 2 for a monster, by unit id),
// and copies three values (+0x58..+0x60 of the source) into the destination at +0x44.
#include "D2Assert.h"

struct D2UnitStrc;

struct AiPetSource
{
    unsigned char pad0000[0x50];
    D2UnitStrc* pTarget;                               // +0x50
    int nValue58;                                      // +0x58
    int nValue5C;                                      // +0x5C
    int nValue60;                                      // +0x60
};

struct AiPetDestination
{
    unsigned char pad0000[0x44];
    int nValue44;                                      // +0x44
    int nValue48;                                      // +0x48
    int nValue4C;                                      // +0x4C
};

struct AiPetCallbackContext
{
    D2UnitStrc** ppMonster;                            // +0x00
    AiPetSource* pSource;                              // +0x08
    AiPetDestination*** pppDestination;                // +0x10
    bool bEnabled;                                     // +0x18
};

void sub_00000001405449A0(D2UnitStrc* pMonster);   // 0x00000001405449A0
void sub_00000001405459A0(D2UnitStrc* pMonster, int nKind, int nUnitId);   // 0x00000001405459A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330

// 0x00000001405D2170
void sub_00000001405D2170_ApplyTarget(AiPetCallbackContext* pContext)
{
    if (!pContext->bEnabled)
    {
        return;
    }

    AiPetDestination** ppDestination = *pContext->pppDestination;
    AiPetSource* pSource = pContext->pSource;
    D2UnitStrc* pMonster = *pContext->ppMonster;
    D2UnitStrc* pTarget = pSource->pTarget;
#line 275 "D2Game\\src\\Ai\\AiPet.cpp"
    D2_ASSERT(pMonster);

    sub_00000001405449A0(pMonster);
    if (pTarget)
    {
        switch (UNITS_GetUnitType(pTarget))
        {
        case 0:
#line 286 "D2Game\\src\\Ai\\AiPet.cpp"
            sub_00000001405459A0(pMonster, 1, UNITS_GetUnitId(pTarget, __FILE__, __LINE__));
            break;
        case 1:
#line 289 "D2Game\\src\\Ai\\AiPet.cpp"
            sub_00000001405459A0(pMonster, 2, UNITS_GetUnitId(pTarget, __FILE__, __LINE__));
            break;
        }
    }

    (*ppDestination)->nValue44 = pSource->nValue58;
    (*ppDestination)->nValue48 = pSource->nValue5C;
    (*ppDestination)->nValue4C = pSource->nValue60;
}
