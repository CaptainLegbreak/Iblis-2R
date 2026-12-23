// argument 4 of sub_00000001403B6880 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    void* pData;                            // 0x010
    char p018[0x10C];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x4];
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
};
struct Record_1401B7560
{
    char p000[0x25];
    unsigned char nFlags25;                 // 0x025
    char p026[0xEC];
    signed char nPetType;                       // 0x112
    char p113;
    int nPetMax;                            // 0x114
    char p118[0x78];
    int dwCalc[4];                          // 0x190
};
struct DataTables_140467800
{
    char p0000[0xF98];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    DataTables_140467800* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2SummonArgStrc
{
    unsigned long long dwFlags;             // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    short nMonster;                         // 0x10
    short n12;                              // 0x12
    int nAiState;                           // 0x14
    int nMode;                              // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
    int nPetType;                           // 0x24
    int nPetMax;                            // 0x28
    int n2C;                                // 0x2C

    D2SummonArgStrc() {}
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001403B6880(D2UnitStrc* pUnit, int nArg2, int nArg3, void* pArg4, int* pArg5, int* pArg6, int* pArg7);   // 0x00000001403B6880
// iblis: differs D2UnitStrc is the unit that the definition calls Unit
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
// iblis: differs the same call, with the game, unit and argument types this unit uses
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
int sub_000000014045D090(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nLevel, int nBonus);   // 0x000000014045D090
// iblis: differs the game and unit types go by the names of this unit
void sub_000000014045C8F0(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x000000014045C8F0

__forceinline DataTables_140467800* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int GetNode(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nNode;
}

// Makes the skill's pet where the unit aims, with the unit as its owner, and gives it the skill's levels.
// 0x0000000140467800
int sub_0000000140467800(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (pSkillsTxt)
    {
        int nMode;
        // the fourth argument is never read, and the link removed it
        const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, nullptr, &nMode, nullptr, nullptr);
        if (nMonster < 0)
            return 0;
        const int nSigned = pSkillsTxt->nPetType;
        if (nSigned < 0 || nSigned >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount)
            return 0;
        const int nType = static_cast<unsigned char>(nSigned);
        const unsigned char nPetType = nType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount ? 0 : nType;
        if (pUnit)
            pUnit->dwFlagEx |= 0x40;
        int nX;
        int nY;
        if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
            return 0;
        D2SummonArgStrc tArg;
        tArg.dwFlags = 0;
        tArg.n12 = 0;
        tArg.nX = 0;
        tArg.nY = 0;
        tArg.n2C = 0;
        tArg.pOwner = pUnit;
        tArg.nMonster = nMonster;
        tArg.nAiState = 0;
        tArg.nMode = nMode;
        tArg.nPetType = nPetType;
        tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
        D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
        if (!pPet)
            return 0;
        sub_00000001404367B0(pGame, pPet, nullptr, GetNode(pUnit));
        int nBase = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwCalc[1], nSkill, nLevel);
        if (nBase < 1)
            nBase = 1;
        sub_000000014045D090(pGame, pUnit, pPet, nBase, nLevel);
        sub_000000014045C8F0(pGame, pUnit, pPet, nSkill, nLevel, pUnit->dwOwnerGUID, 0);
        return 1;
    }
    return 0;
}
