// 0x00000001405D7B60  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). 0x1405D7E10 for a pet that dies with its owner: without a living owner it kills itself
// (0x14044DB20); otherwise, in the idle AI state (mode 0, step 1), it fills its AI parameters
// (0x1405D83E0), follows an owner who is too far (0x1405D3170), runs the AI type's own step, then, when the owner
// exists and the pet stands (mode 1) or can act, picks an action (0x1405D4960) and, with none picked, ends its event
// and follows or idles 15 frames. AiPetParams as in the verified 0x1405D83E0; 0x1405D3170 is verified.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);           // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct AiPetEntry
{
    unsigned char data[0x10];
};

struct AiPetEntryVector
{
    AiPetEntry* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bInline : 1;                    // the top bit: inline storage
    AiPetEntry aInline[25];                            // +0x18

    // the stores in this order: with the size and the capacity written next to each other, MSVC merges them
    __forceinline AiPetEntryVector()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 25;
        bInline = 1;
    }

    __forceinline ~AiPetEntryVector()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct AiPetParams
{
    int nValue00 = 784;                                // +0x00
    int nValue04 = 2500;                               // +0x04
    int nValue08 = 60;                                 // +0x08
    int nValue0C = 0;                                  // +0x0C
    int nValue10 = 0;                                  // +0x10
    short nValue14 = 0;                                // +0x14
    int nValue18 = 0;                                  // +0x18
    bool bValue1C = false;                             // +0x1C
    int nValue20 = 0;                                  // +0x20
    int nValue24 = 16;                                 // +0x24
    bool bValue28 = false;                             // +0x28
    int nValue2C = 0;                                  // +0x2C
    int nValue30 = 0;                                  // +0x30
    int nValue34 = 225;                                // +0x34
    int nValue38 = 0;                                  // +0x38
    int nValue3C = 25;                                 // +0x3C
    int nValue40 = 625;                                // +0x40
    int nValue44 = 0;                                  // +0x44
    int nValue48 = 0;                                  // +0x48
    int nValue4C = 0;                                  // +0x4C
    long long nValue50 = 0;                            // +0x50
    int nValue58 = -1;                                 // +0x58
    int nValue5C = 0;                                  // +0x5C
    int nValue60 = 0;                                  // +0x60
    int nValue64 = 0;                                  // +0x64
    int nValue68 = 0;                                  // +0x68
    int nValue6C = 0;                                  // +0x6C
    int nPetCount = 0;                                 // +0x70
    AiPetEntryVector tPets;                            // +0x78

    AiPetParams()
    {
    }

};

struct AiPetRecord
{
    unsigned char aData[0x28];
};

struct AiPetRecordList
{
    AiPetRecord* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;
    AiPetRecord aInline[16];

    __forceinline AiPetRecordList()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 16;
        bInline = 1;
    }

    __forceinline ~AiPetRecordList()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct AiPetChoice
{
    int nAction;
    int nTarget;
};

struct AiPetDecision
{
    unsigned char pad0000[0x30];
    AiPetChoice tChoice;
};

struct D2AiControlStrc
{
    int nState;
    unsigned char pad0004[0xC];
    int nStep;
};

typedef void (*AiPetStepFn)(D2GameStrc* pGame, D2UnitStrc* pMonster, D2AiControlStrc** ppControl);

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit); // 0x000000014034AB60
int sub_000000014034C390(D2UnitStrc* pUnit); // 0x000000014034C390
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkill); // 0x000000014048B890
int sub_000000014034C2C0(D2UnitStrc* pUnit); // 0x000000014034C2C0
void sub_000000014044DB20(D2GameStrc* pGame, D2UnitStrc* pVictim, D2UnitStrc* pKiller, int bFlag); // 0x000000014044DB20
D2UnitStrc* sub_00000001404A53C0(D2UnitStrc* pMonster); // 0x00000001404A53C0
void AITACTICS_Idle(D2GameStrc*, D2UnitStrc*, int); // 0x00000001404A6D10
int sub_00000001405AB610(D2UnitStrc* pUnit, D2UnitStrc* pOther); // 0x00000001405AB610
// iblis: differs the second argument is the unit the distance is measured to (rdx is read)
bool sub_00000001405D3170_FollowOwner(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, AiPetParams* pParams); // 0x00000001405D3170
AiPetDecision sub_00000001405D4960(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, AiPetParams* pParams, AiPetRecordList* pRecords, int nFlags, void* pFilter); // 0x00000001405D4960
void sub_00000001405D83E0_InitPetParams(D2GameStrc* pGame, D2UnitStrc* pSelf, D2UnitStrc* pOwner, AiPetParams* pParams); // 0x00000001405D83E0

// 0x00000001405D7B60
void sub_00000001405D7B60(D2GameStrc* pGame, D2UnitStrc* pMonster, D2AiControlStrc** ppControl, AiPetStepFn pfStep)
{
    if ((*ppControl)->nState != 0 || (*ppControl)->nStep != 1)
        return;

    D2UnitStrc* pOwner = sub_00000001404A53C0(pMonster);
    if (!pOwner || sub_000000014034C2C0(pOwner))
    {
        if (!sub_000000014034C2C0(pMonster))
            sub_000000014044DB20(pGame, pMonster, nullptr, 1);
        return;
    }

    AiPetParams tParams;
    sub_00000001405D83E0_InitPetParams(pGame, pMonster, pOwner, &tParams);
    if (sub_00000001405AB610(pMonster, pOwner) > tParams.nValue00 && sub_00000001405D3170_FollowOwner(pGame, pMonster, pOwner, &tParams))
        return;

    if (pfStep)
        pfStep(pGame, pMonster, ppControl);

    if (UNITS_GetUnitMode(pMonster) != 1 && !sub_000000014034C390(pMonster))
        return;

    AiPetRecordList tRecords;
    const AiPetChoice tChoice = sub_00000001405D4960(pGame, pMonster, pOwner, &tParams, &tRecords, 0, nullptr).tChoice;
    if (!tChoice.nTarget)
    {
        EVENT_DeleteEvent(pGame, pMonster, 2, 0);
        if (!sub_00000001405D3170_FollowOwner(pGame, pMonster, pOwner, &tParams))
            AITACTICS_Idle(pGame, pMonster, 15);
    }
}
