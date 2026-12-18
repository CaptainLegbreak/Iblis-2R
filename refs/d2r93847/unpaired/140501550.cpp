// 0x0000000140501550  D2Game\src\Player\PlayerPets.cpp
// D2R-only (player pets). Adds a pet to a player: first removes the player's pets of the other types in the same
// PetType group (+0x0C), sets the type's maximum (0x140501830), adds the pet to the type's list (0x140500D80) and
// tells every player about it (0x140501CC0 through 0x140490D00). Structures as the verified PlayerPets functions name
// them; the PetType record is CmnAccess.h's accessor through the verified 0x14013A4F0.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2PlayerPetListStrc;
struct D2PlayerPetEntryStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;
};

struct PetTypeRecord
{
    unsigned char pad0000[0xC];
    short nIconGroup;
};

struct D2PetInfoStrc
{
    int nValue00;
    int nValue04;
    int nValue08;
};

struct D2PetArgStrc
{
    int nPetGUID;
    int nUnitGUID;
    unsigned short nPetClass;
    unsigned short nUnused;
    int nPetType;
    D2PetInfoStrc tPetInfo;
};

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x98];
    D2PlayerPetListStrc* pPetList;
};

PetTypeRecord* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataSet, int nPetType); // 0x000000014013A4F0
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the callers pass the data set as a byte (movzx ecx), as the verified 0x1400975B0 declares it
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit); // 0x000000014034B240
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
void sub_0000000140490D00(D2GameStrc* pGame, void (*pfIterate)(D2GameStrc*, D2UnitStrc*, void*), void* pArg); // 0x0000000140490D00
D2UnitStrc* sub_00000001404FF1A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int bAlive); // 0x00000001404FF1A0
void sub_00000001404FFD30(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue); // 0x00000001404FFD30
bool sub_0000000140500D80_AddPet(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, D2UnitStrc* pPet, int nUnused, const D2PetInfoStrc* pPetInfo); // 0x0000000140500D80
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType); // 0x00000001405013F0
void sub_0000000140501830_SetPetTypeMax(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int nMax, bool bUpdate); // 0x0000000140501830
void sub_0000000140501CC0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg); // 0x0000000140501CC0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x0000000140501550
void sub_0000000140501550_Spawn(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, int nPetType, int nMax, const D2PetInfoStrc* pPetInfo)
{
    if (UNITS_GetUnitType(pPlayer) != 0 || nPetType <= 0)
        return;

    if (nPetType >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount))
        return;

    if (UNITS_GetUnitType(pPlayer) == 0)
    {
        if (PetTypeRecord* pPetTypeTxt = sub_000000014013A4F0_GetPetTypeRecord(pGame->nDataSet, nPetType))
        {
            const short nGroup = pPetTypeTxt->nIconGroup;
            if (nGroup > 0)
            {
                for (int i = 0; i < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount); ++i)
                {
                    if (i == nPetType)
                        continue;

                    PetTypeRecord* pOther = sub_000000014013A4F0_GetPetTypeRecord(pGame->nDataSet, i);
                    if (!pOther || pOther->nIconGroup != nGroup)
                        continue;

                    for (D2UnitStrc* pOld = sub_00000001404FF1A0(pGame, pPlayer, i, 1); pOld; pOld = sub_00000001404FF1A0(pGame, pPlayer, i, 1))
                    {
#line 382 "D2Game\\src\\Player\\PlayerPets.cpp"
                        sub_00000001404FFD30(pGame, pPlayer, UNITS_GetUnitId(pOld, __FILE__, __LINE__), 1);
                    }
                }
            }
        }
    }

    sub_0000000140501830_SetPetTypeMax(pGame, pPlayer, nPetType, nMax, true);

    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
#line 920 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(pPlayerData);
    if (!pPlayerData || !pPlayerData->pPetList)
        return;

    D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(pGame->nDataSet, pPlayerData->pPetList, nPetType);
    if (!pEntry || !sub_0000000140500D80_AddPet(pGame, pPlayer, pEntry, pPet, nMax, pPetInfo))
        return;

    D2PetArgStrc tArg;
    tArg.nUnused = 0;
    tArg.nPetType = nPetType;
#line 944 "D2Game\\src\\Player\\PlayerPets.cpp"
    tArg.nPetGUID = UNITS_GetUnitId(pPet, __FILE__, __LINE__);
#line 945 "D2Game\\src\\Player\\PlayerPets.cpp"
    tArg.nPetClass = UNITS_GetUnitClassId(pPet, __FILE__, __LINE__);
#line 946 "D2Game\\src\\Player\\PlayerPets.cpp"
    tArg.nUnitGUID = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
    tArg.tPetInfo.nValue08 = pPetInfo->nValue08;
    tArg.tPetInfo.nValue00 = pPetInfo->nValue00;
    tArg.tPetInfo.nValue04 = pPetInfo->nValue04;
    sub_0000000140490D00(pGame, sub_0000000140501CC0, &tArg);
}
