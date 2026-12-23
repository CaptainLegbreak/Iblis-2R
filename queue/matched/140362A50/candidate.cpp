#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2PetTypeTxt
{
    char unk0x00[0xC];
    short nGroup;                           // 0x0C
    short nBaseMax;                         // 0x0E
    char unk0x10[0xB8];
};
struct D2DataTablesStrc
{
    char unk0x00[0x12F8];
    D2PetTypeTxt* pPetTypeTxt;              // 0x12F8
    unsigned long long nRecords_12F8;       // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

D2UnitStrc* sub_0000000140365500(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int bIncludeDead);   // 0x0000000140365500
void sub_00000001403632B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nUnitId, int bKill);   // 0x00000001403632B0

inline int DATATBLS_GetPetTypeCount(unsigned char nVersion)
{
    return static_cast<int>(DATATBLS_GetDataTables(nVersion)->nRecords_12F8);
}

__forceinline const D2PetTypeTxt* DATATBLS_GetPetTypeTxtRecord(unsigned char nVersion, int nPetType)
{
    const D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (nPetType >= 0 && static_cast<unsigned long long>(nPetType) < pTables->nRecords_12F8)
        return &pTables->pPetTypeTxt[nPetType];
    return nullptr;
}

// Kills a player's pets of every other type that shares the group of this pet type.
// 0x0000000140362A50
void sub_0000000140362A50(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType)
{
    if (!pPlayer || pPlayer->dwUnitType != 0)
        return;
    const D2PetTypeTxt* pRecord = DATATBLS_GetPetTypeTxtRecord(pGame->nItemsTxtVersion, nPetType);
    if (!pRecord)
        return;
    const short nGroup = pRecord->nGroup;
    if (nGroup <= 0)
        return;
    for (int i = 0; i < DATATBLS_GetPetTypeCount(pGame->nItemsTxtVersion); ++i)
    {
        if (i == nPetType)
            continue;
        const D2PetTypeTxt* pOther = DATATBLS_GetPetTypeTxtRecord(pGame->nItemsTxtVersion, i);
        if (!pOther || pOther->nGroup != nGroup)
            continue;
        while (D2UnitStrc* pPet = sub_0000000140365500(pGame, pPlayer, i, 1))
            sub_00000001403632B0(pGame, pPlayer, pPet->id, 1);
    }
}
