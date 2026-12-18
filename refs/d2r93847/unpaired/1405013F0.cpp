// 0x00000001405013F0  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). The entry of a pet list for a pet type, or null for a type outside PetType.txt (asserted).
// The count goes through Fog's NarrowCast, as in 0x1404FF0E0 (its caller).
#include "D2Assert.h"

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12E0];
    unsigned long long nPetTypeTxtRecordCount;         // +0x12E0
};

struct D2PlayerPetEntryStrc
{
    unsigned char pad0000[0x20];
};

struct D2PlayerPetListStrc
{
    D2PlayerPetEntryStrc* pEntries;                    // +0x00
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001405013F0
D2PlayerPetEntryStrc* sub_00000001405013F0_GetEntry(unsigned char nDataSet, D2PlayerPetListStrc* pPetList, int nPetType)
{
#line 126 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_ASSERT(nPetType >= 0 && nPetType < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nPetTypeTxtRecordCount));

    if (nPetType >= 0 && nPetType < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nPetTypeTxtRecordCount))
    {
        return &pPetList->pEntries[nPetType];
    }

    return nullptr;
}
