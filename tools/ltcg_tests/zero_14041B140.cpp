// argument 4 of sub_000000014036AB50 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x7C];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x89];
    unsigned char tableIndex;               // 0x1BD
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
struct DataTables_14041B140
{
    char p0000[0x298];
    int nStates;                            // 0x0298
    char p02D4[0x1044];
    int nPetTypeCount;                      // 0x12E0
};
struct D2DataTablesSlotStrc
{
    DataTables_14041B140* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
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
struct Record_140180910
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
int sub_000000014036AB50(D2UnitStrc* pUnit, int nArg2, int nArg3, void* pArg4, int* pArg5, int* pArg6, int* pArg7);   // 0x000000014036AB50
// iblis: differs D2UnitStrc is the unit that the definition calls Unit
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
D2UnitStrc* sub_00000001403690A0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403690A0
// iblis: differs the same call, with the game, unit and argument types this unit uses
void sub_00000001403EAB20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001403EAB20
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void D2GAME_SetSummonPassiveStats(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x0000000140411140

__forceinline DataTables_14041B140* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int GetNode(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nNode;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xAF0);
}

__forceinline void EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < 0)
        return;
    D2_ASSERT(pUnit);
    if (nState < GetTables(pUnit->tableIndex)->nStates)
    {
        D2StatListStrc* pStats = pUnit->stats;
        if (pStats && pStats->nFlags < 0 && nState < 511)
        {
            const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
            const unsigned int nMask = 1u << (unsigned(nState) & 31);
            const unsigned int nOld = StateBits(pStats)[nIndex];
            StateBits(pStats)[nIndex] = nOld | nMask;
            if (!(nOld & nMask))
            {
                const unsigned char nVersion = pUnit->tableIndex;
                const unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
                StateBits(pStats)[nIndex + nOffset] |= nMask;
                Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_0000000140262540(pUnit);
    }
}

// Makes the skill's pet beside the unit in its eighth mode, marks it with state 150 and gives it the skill's levels.
// 0x000000014041B140
int sub_000000014041B140(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkill);
    if (pSkillsTxt)
    {
        int nMode;
        // the fourth argument is never read, and the link removed it
        const int nMonster = sub_000000014036AB50(pUnit, 0, nSkill, nullptr, &nMode, nullptr, nullptr);
        if (nMonster < 0)
            return 0;
        const int nSigned = pSkillsTxt->nPetType;
        if (nSigned < 0 || nSigned >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount)
            return 0;
        const int nType = static_cast<unsigned char>(nSigned);
        const unsigned char nPetType = nType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount ? 0 : nType;
        if (pUnit)
            pUnit->dwFlagEx |= 0x40;
        D2SummonArgStrc tArg;
        tArg.dwFlags = 0;
        tArg.n12 = 0;
        tArg.nX = 0;
        tArg.nY = 0;
        tArg.n2C = 0;
        tArg.pOwner = pUnit;
        tArg.nMonster = nMonster;
        tArg.nAiState = 0;
        tArg.nMode = 8;
        tArg.nPetType = nPetType;
        tArg.nPetMax = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
        D2UnitStrc* pPet = sub_00000001403690A0(pGame, &tArg);
        if (!pPet)
            return 0;
        sub_00000001403EAB20(pGame, pPet, nullptr, GetNode(pUnit));
        EnableState(pPet, 150);
        const int nCalc = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwCalc[1], nSkill, nLevel);
        STATLIST_SetUnitStat(pPet, 12, nCalc < 1 ? 1 : nCalc, 0);
        D2GAME_SetSummonPassiveStats(pGame, pUnit, pPet, nSkill, nLevel, pUnit->dwOwnerGUID, 0);
        return 1;
    }
    return 0;
}
