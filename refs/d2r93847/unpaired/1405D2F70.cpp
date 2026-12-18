// 0x00000001405D2F70  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). One think step of a pet monster: fills its AI parameters from the owner (0x1405D8090), ends its
// current event, then tries (in order) to follow an owner who is too far (0x1405D3170), to act outside town
// (0x1405D3530) and to follow again, else idles 15 frames. A scope guard applies the chosen target on the way out
// (0x1405D2170). AiPetParams as in the verified 0x1405D83E0, the guard's context as in 0x1405D2170.

struct D2UnitStrc;
struct D2GameStrc;
struct D2ActiveRoomStrc;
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

struct AiPetDestination;

struct AiPetCallbackContext
{
    D2UnitStrc** ppMonster;
    AiPetParams* pSource;
    AiPetDestination*** pppDestination;
    bool bEnabled;

    __forceinline ~AiPetCallbackContext();
};

int sub_00000001402F0750(D2ActiveRoomStrc* pRoom); // 0x00000001402F0750
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014034B440
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkill); // 0x000000014048B890
D2UnitStrc* sub_00000001404A53C0(D2UnitStrc* pMonster); // 0x00000001404A53C0
void AITACTICS_Idle(D2GameStrc*, D2UnitStrc*, int); // 0x00000001404A6D10
int sub_00000001405AB610(D2UnitStrc* pUnit, D2UnitStrc* pOther); // 0x00000001405AB610
// iblis: differs the second argument is the unit the distance is measured to (rdx is read)
void sub_00000001405D2170_ApplyTarget(AiPetCallbackContext* pContext); // 0x00000001405D2170
bool sub_00000001405D3170(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, AiPetParams* pParams); // 0x00000001405D3170
bool sub_00000001405D3530(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, AiPetParams* pParams); // 0x00000001405D3530
void sub_00000001405D8090(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, AiPetDestination** ppDestination, AiPetParams* pParams); // 0x00000001405D8090

__forceinline AiPetCallbackContext::~AiPetCallbackContext()
{
    sub_00000001405D2170_ApplyTarget(this);
}

// 0x00000001405D2F70
void sub_00000001405D2F70_Think(D2GameStrc* pGame, D2UnitStrc* pMonster, AiPetDestination** ppDestination)
{
    D2UnitStrc* pOwner = sub_00000001404A53C0(pMonster);
    AiPetParams tParams;
    sub_00000001405D8090(pGame, pMonster, pOwner, ppDestination, &tParams);
    AiPetCallbackContext tGuard{&pMonster, &tParams, &ppDestination, true};

    EVENT_DeleteEvent(pGame, pMonster, 2, 0);
    if (pOwner && sub_00000001405AB610(pMonster, pOwner) > tParams.nValue00 && sub_00000001405D3170(pGame, pMonster, pOwner, &tParams))
        return;

    if (!sub_00000001402F0750(UNITS_GetRoom(pMonster)) && (!pOwner || !sub_00000001402F0750(UNITS_GetRoom(pOwner)))
        && sub_00000001405D3530(pGame, pMonster, pOwner, &tParams))
        return;

    if (sub_00000001405D3170(pGame, pMonster, pOwner, &tParams))
        return;

    AITACTICS_Idle(pGame, pMonster, 15);
}
