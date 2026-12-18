// 0x00000001404FFF00  D2Game\src\Player\PlayerPets.cpp
// PLAYERPETS_SendPetsToClient, from Iblis-Codex (0x00574F80 in 1.14d): sends the client one packet per live pet of the
// player, 0x81 with the hireling info for a mercenary (pet type 7, also refreshing it) and 0x7A for the others. D2R
// reads the PetType.txt count through Fog's NarrowCast and the ids through the asserting accessors. Structures as the
// verified PlayerPets functions name them (0x1404FE960).
#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2ClientStrc;

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;
};

struct D2PetInfoStrc
{
    int nValue00;
    int nValue04;
    int nValue08;
};

struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;
    int nPetId;
    D2PetInfoStrc tPetInfo;
    unsigned char pad0014[0x18 - 0x14];
    D2PlayerPetNodeStrc* pNext;
};

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;
    unsigned char pad0008[0x18];
};

struct D2PlayerPetListStrc
{
    D2PlayerPetEntryStrc* pEntries;
};

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x98];
    D2PlayerPetListStrc* pPetList;
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the callers pass the data set as a byte (movzx ecx), as the verified 0x1400975B0 declares it
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit); // 0x000000014034B240
void sub_000000014034DC80(D2UnitStrc* pUnit, int bUpdate); // 0x000000014034DC80
void sub_0000000140480CA0(D2ClientStrc* pClient, bool bAdd, int nPetType, int nPetId, int nOwnerId, unsigned short nClassId); // 0x0000000140480CA0
void sub_0000000140480DF0(D2ClientStrc* pClient, bool bAdd, int nPetType, int nPetId, int nOwnerId, unsigned short nClassId, int nInfo08, int nInfo00, int nInfo04); // 0x0000000140480DF0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID); // 0x000000014048FE80
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit); // 0x000000014048FF00

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001404FFF00
void PLAYERPETS_SendPetsToClient(D2ClientStrc* pClient, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pPlayer);
#line 1727 "D2Game\\src\\Player\\PlayerPets.cpp"
    const int nPlayerId = UNITS_GetUnitId(pPlayer, __FILE__, __LINE__);
    if (!pPlayerData || !pGame)
        return;

    D2PlayerPetListStrc* pPetList = pPlayerData->pPetList;
    if (!pPetList)
        return;

    const unsigned char nDataSet = UNITS_GetDataSet(pPlayer);
    for (int nPetType = 0; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nPetTypeTxtRecordCount); ++nPetType)
    {
        D2PlayerPetEntryStrc* pEntry = &pPetList->pEntries[nPetType];
        if (!pEntry)
            continue;

        for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNode->pNext)
        {
            if (pNode->nFlags & 1)
                continue;

            D2UnitStrc* pPet = SUNIT_GetServerUnit(pGame, 1, pNode->nPetId);
            if (!pPet)
                continue;

            switch (nPetType)
            {
            case 7:
            {
                const int nInfo04 = pNode->tPetInfo.nValue04;
                const int nInfo00 = pNode->tPetInfo.nValue00;
                const int nInfo08 = pNode->tPetInfo.nValue08;
#line 1771 "D2Game\\src\\Player\\PlayerPets.cpp"
                sub_0000000140480DF0(pClient, true, 7, pNode->nPetId, nPlayerId, UNITS_GetUnitClassId(pPet, __FILE__, __LINE__),
                    nInfo08, nInfo00, nInfo04);
            }
                sub_000000014034DC80(pPet, 1);
                break;
            default:
#line 1762 "D2Game\\src\\Player\\PlayerPets.cpp"
                sub_0000000140480CA0(pClient, true, nPetType, pNode->nPetId, nPlayerId, UNITS_GetUnitClassId(pPet, __FILE__, __LINE__));
                break;
            }
        }
    }
}
