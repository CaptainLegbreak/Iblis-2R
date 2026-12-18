// iblis: std:c++17
// Ported from D2R 93847 0x00000001405D83E0 by tools/port93847.py (pair: compiled-similar, high). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x000000014034B9D0, 0x00000001404FF990, 0x00000001405D8560
// INLINE? 0x000000014034B9D0 has no pair here, and 93847 verified it: refs/d2r93847/inline/14034B9D0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x00000001404FF990 has no pair here, and 93847 verified it: refs/d2r93847/inline/1404FF990.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// 0x00000001404B85A0  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). Resets a pet's AI parameters to their defaults (a temporary moved in through the parameters'
// move assignment, 0x1405D2260), sets the first four values to 784, 2500, 60 and 0, and when the owner is a
// player, runs 0x1405D8560 over the owner's other pets (PLAYERPETS, 0x1404FF990) to gather them into the parameters.

struct D2UnitStrc;
struct D2GameStrc;
struct D2AllocatorStrc;

struct D2AllocatorVTableStrc
{
    void (*pReserved[4])();
    void (*pfFree)(D2AllocatorStrc*, void*);           // +0x20
};

struct D2AllocatorStrc
{
    const D2AllocatorVTableStrc* pVTable;
};

D2AllocatorStrc* FOG_GetAllocator();   // 0x0000000140BB4BD0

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
            D2AllocatorStrc* const pAllocator = FOG_GetAllocator();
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

    AiPetParams& operator=(AiPetParams&& tOther);   // 0x00000001404B83C0
};

struct AiPetGatherContext
{
    D2UnitStrc* pSelf;                                 // +0x00
    AiPetParams* pParams;                              // +0x08
};

struct D2UnitStrc{int type;};
void GatherPet(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,void*); // 0x00000001404B7DA0
void sub_0000000140365260(D2GameStrc*,D2UnitStrc*,void(*)(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,void*),void*); // 0x0000000140365260
// D2MOO PlayerPets.cpp969 actual four-argument PLAYERPETS_IteratePets; obsolete old-build fifth flag removed.
// 0x00000001404B85A0
void sub_00000001404B85A0_InitPetParams(D2GameStrc* pGame, D2UnitStrc* pSelf, D2UnitStrc* pOwner, AiPetParams* pParams)
{
    *pParams = AiPetParams();
    pParams->nValue00 = 784;
    pParams->nValue04 = 2500;
    pParams->nValue08 = 60;
    pParams->nValue0C = 0;

    if (pOwner && pOwner->type == 0)
    {
        AiPetGatherContext tContext;
        tContext.pSelf = pSelf;
        tContext.pParams = pParams;
        sub_0000000140365260(pGame,pOwner,GatherPet,&tContext);
    }
}

