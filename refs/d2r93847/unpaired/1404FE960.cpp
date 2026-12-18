// 0x00000001404FE960  D2Game\src\Player\PlayerPets.cpp
// PLAYERPETS_MarkPetAlive, from Iblis-Codex (0x00574AB0 in 1.14d): finds the pet's entry among the player's pets of
// every type from 1, clears its flag bit 0 and tells every living player about it (0x140501CC0 per player). D2R reads
// the PetType.txt count through Fog's NarrowCast on every pass and sends the whole pet info.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2PetInfoStrc
{
    int nValue00;                                      // +0x00
    int nValue04;                                      // +0x04
    int nValue08;                                      // +0x08
};

struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;                               // +0x00
    int nPetId;                                        // +0x04
    D2PetInfoStrc tPetInfo;                            // +0x08
    unsigned char pad0014[0x18 - 0x14];
    D2PlayerPetNodeStrc* pNext;                        // +0x18
};

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;                        // +0x00
};

struct D2PlayerPetListStrc;

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x98];
    D2PlayerPetListStrc* pPetList;                     // +0x98
};

struct D2PetArgStrc
{
    int nPetGUID;                                      // +0x00
    int nUnitGUID;                                     // +0x04
    unsigned short nPetClass;                          // +0x08
    unsigned short nUnused;                            // +0x0A
    int nPetType;                                      // +0x0C
    D2PetInfoStrc tPetInfo;                            // +0x10
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet);   // 0x0000000140300A90
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType);   // 0x00000001405013F0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void sub_0000000140501CC0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x0000000140501CC0
void sub_0000000140490D00(D2GameStrc* pGame, void (*pfIterate)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x0000000140490D00

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001404FE960
int PLAYERPETS_MarkPetAlive(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
#line 1088 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pPlayerData);

    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
    {
        return 0;
    }

    for (int nPetType = 1; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount); ++nPetType)
    {
        D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(pGame->nDataSet, pPetList, nPetType);
        if (pEntry)
        {
            for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNode->pNext)
            {
#line 1102 "D2Game\\src\\Player\\PlayerPets.cpp"
                if (pNode->nPetId == UNITS_GetUnitId(pPet, __FILE__, __LINE__))
                {
                    pNode->nFlags &= ~1;
                    D2PetArgStrc tArg = {};
                    tArg.nPetType = nPetType;
                    tArg.nPetGUID = pNode->nPetId;
#line 1112 "D2Game\\src\\Player\\PlayerPets.cpp"
                    tArg.nPetClass = UNITS_GetUnitClassId(pPet, __FILE__, __LINE__);
                    tArg.nUnitGUID = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
                    tArg.tPetInfo.nValue08 = pNode->tPetInfo.nValue08;
                    tArg.tPetInfo.nValue00 = pNode->tPetInfo.nValue00;
                    tArg.tPetInfo.nValue04 = pNode->tPetInfo.nValue04;
                    sub_0000000140490D00(pGame, sub_0000000140501CC0, &tArg);
                    return 1;
                }
            }
        }
    }

    return 0;
}
