// 0x00000001405000F0  D2Game\src\Player\PlayerPets.cpp
// D2R-only (player pets). Refreshes a player's pets: drops every pet (but mercenaries, type 7) whose unit is gone or
// dead, then sends the player's client (0x140480AD0) each live pet of the types PetType.txt flags for it (+0x04 with
// the mask at 0x141D996D8). The PetType record is CmnAccess.h's accessor (line 1623), as in the verified
// 0x14013A4F0; structures as the verified PlayerPets functions name them.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2PlayerPetListStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;
};

struct D2PetTypeTxt
{
    unsigned char pad0000[0x4];
    unsigned char nFlags04;
    unsigned char pad0005[0xC3];
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const unsigned long long* pIndex, const unsigned long long* pSize); // 0x0000000140075BF0

template<class Row> struct BlzVector
{
    Row* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    unsigned long long nReserved;

    __forceinline unsigned long long size() const { return nSize; }

    __forceinline Row& operator[](unsigned long long n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12D8];
    BlzVector<D2PetTypeTxt> tPetTypes;
};

struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;
    int nPetId;
    unsigned char pad0008[0x10];
    D2PlayerPetNodeStrc* pNext;
};

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;
};

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x98];
    D2PlayerPetListStrc* pPetList;
};

extern const unsigned int gInTownMask; // 0x0000000141D996D8

D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the callers pass the data set as a byte (movzx ecx), as the verified 0x1400975B0 declares it
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit); // 0x000000014034B240
int sub_000000014034C2C0(D2UnitStrc* pUnit); // 0x000000014034C2C0
void sub_0000000140480AD0(D2ClientStrc* pClient, D2UnitStrc* pPet); // 0x0000000140480AD0
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer); // 0x000000014048FDE0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID); // 0x000000014048FE80
void sub_00000001404FFD30(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue); // 0x00000001404FFD30
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType); // 0x00000001405013F0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

static __forceinline D2PetTypeTxt* DATATBLS_GetPetTypeTxtRecord(unsigned char nDataSet, int nPetType)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nDataSet);
#line 1623 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nPetType >= 0 && static_cast<unsigned long long>(nPetType) < pTables->tPetTypes.size());
    if (nPetType < 0 || static_cast<unsigned long long>(nPetType) >= pTables->tPetTypes.size())
        return nullptr;
    return &pTables->tPetTypes[nPetType];
}

// 0x00000001405000F0
void sub_00000001405000F0_RefreshPets(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerPetListStrc* pPetList = UNITS_GetPlayerData(pPlayer)->pPetList;
    if (!pPetList)
        return;

    for (int nPetType = 1; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->tPetTypes.size()); ++nPetType)
    {
        D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(pGame->nDataSet, pPetList, nPetType);
        if (!pEntry || nPetType == 7)
            continue;

        D2PlayerPetNodeStrc* pNext;
        for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNext)
        {
            pNext = pNode->pNext;
            D2UnitStrc* pPet = SUNIT_GetServerUnit(pGame, 1, pNode->nPetId);
            if (!pPet || sub_000000014034C2C0(pPet))
                sub_00000001404FFD30(pGame, pPlayer, pNode->nPetId, 0);
        }
    }

    D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pPlayer);
    for (int nPetType = 1; nPetType < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->tPetTypes.size()); ++nPetType)
    {
        D2PlayerPetEntryStrc* pEntry = sub_00000001405013F0_GetEntry(pGame->nDataSet, pPetList, nPetType);
        if (!pEntry)
            continue;

        D2PetTypeTxt* pPetTypeTxt = DATATBLS_GetPetTypeTxtRecord(pGame->nDataSet, nPetType);
        if (!pPetTypeTxt || !(pPetTypeTxt->nFlags04 & gInTownMask))
            continue;

        for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNode->pNext)
        {
            if (pNode->nFlags & 1)
                continue;

            if (D2UnitStrc* pPet = SUNIT_GetServerUnit(pGame, 1, pNode->nPetId))
                sub_0000000140480AD0(pClient, pPet);
        }
    }
}
