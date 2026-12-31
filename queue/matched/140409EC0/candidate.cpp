#include "D2Assert.h"

// D2Game SkillWar.cpp: gives the new state to the player's pets, those of one type or all of them.

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x120];
    unsigned int dwFlagEx;                  // 0x124
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
};
struct Record_1401B7560
{
    char unk0x00[0x112];
    char nPetType;                          // 0x112
};
struct D2DataTablesStrc
{
    char unk0x00[0x12E0];
    int nPetTypeCount;                      // 0x12E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct PetContext_140409EC0
{
    Record_1401B7560* pSkill;               // 0x00
    int nSkill;                             // 0x08
    int nLevel;                             // 0x0C
    int nMode;                              // 0x10
};

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int sub_000000014031A2A0(D2UnitStrc* pUnit, int nPetType);   // 0x000000014031A2A0
int sub_000000014031A1C0(D2UnitStrc* pUnit);   // 0x000000014031A1C0
// iblis: differs the definition names the unit UNIT, the rest of this file D2UnitStrc
void sub_0000000140409AC0();   // 0x0000000140409AC0
void sub_0000000140319F80(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pfCallback, void* pContext, int nPetType);   // 0x0000000140319F80
void sub_0000000140319DF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pfCallback, void* pContext);   // 0x0000000140319DF0

__forceinline int GetPetTypeCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nPetTypeCount;
}

__forceinline int GetPetCount(D2GameStrc* pGame, D2UnitStrc* pUnit, int nPetType)
{
    if (nPetType > 0 && nPetType < GetPetTypeCount(pGame->nVersion))
        return sub_000000014031A2A0(pUnit, nPetType);
    else
        return sub_000000014031A1C0(pUnit);
}

// 0x0000000140409EC0
int sub_0000000140409EC0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return 0;

    Record_1401B7560* pSkill = sub_0000000140067390(pGame->nVersion, nSkill);
    if (!pSkill)
        return 0;

    pUnit->dwFlagEx |= 0x40;

    PetContext_140409EC0 tContext;
    tContext.nLevel = nLevel;
    tContext.pSkill = pSkill;
    tContext.nSkill = nSkill;

    int nPetType = pSkill->nPetType;
    switch (static_cast<unsigned int>(GetPetCount(pGame, pUnit, nPetType)))
    {
    case 1: tContext.nMode = 0; break;
    case 2: tContext.nMode = 1; break;
    case 3: tContext.nMode = 2; break;
    default: tContext.nMode = 0; break;
    }

    if (nPetType > 0 && nPetType < GetPetTypeCount(pGame->nVersion))
        sub_0000000140319F80(pGame, pUnit, &sub_0000000140409AC0, &tContext, nPetType);
    else
        sub_0000000140319DF0(pGame, pUnit, &sub_0000000140409AC0, &tContext);

    return 1;
}
