#include "D2Assert.h"
struct PetData
{
    unsigned flags;
    unsigned id;
    char pad8[0x10];
    PetData* next;
};
struct PetList
{
    PetData* first;
    int count;
    char padc[0x14];
};
struct PlayerPets
{
    PetList* lists;
};
struct PlayerData
{
    char pad[0x98];
    PlayerPets* pets;
};
struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    unsigned dwUnitId;
    int mode;
    PlayerData* pPlayerData;
    char pad18[0x140];
    D2UnitStrc* pListNext;
    char pad160[0x5d];
    unsigned char tableIndex;
};
struct D2GameStrc
{
    char pad[0x106];
    unsigned char version;
};
struct Tables_140363C70
{
    char pad[0x1300];
    int count;
};
struct D2DataTablesSlotStrc
{
    Tables_140363C70* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs typed pet-type count view at1300.
inline int Count(unsigned char version)
{
    D2_ASSERT(version >= 1 && version <= 3);
    return g_aDataTables[version].pDataTables->count;
}
inline PlayerData* GetPlayerData(D2UnitStrc* unit)
{
    D2_ASSERT(unit);
    D2_ASSERT(unit->dwUnitType == 0);
    return unit->pPlayerData;
}
// The loop's Count access has already validated the version before this classic raw count lookup.
__forceinline PetList* PetListFromType(PlayerPets* pets, int type, unsigned char version)
{
    if (type < 0 || type >= g_aDataTables[version].pDataTables->count)
        return nullptr;
    return &pets->lists[type];
}
// Actual Iblis-Codex PLAYERPETS_GetPetTypeFromPetGUID00574A20.
// 0x0000000140363C70
int sub_0000000140363C70(D2UnitStrc* player, int guid)
{
    auto data = GetPlayerData(player);
    D2_ASSERT(data);
    if (!data->pets)
        return 0;
    auto v1_ = player->tableIndex;
    for (int type = 1; type < Count(v1_); ++type)
    {
        auto list = PetListFromType(data->pets, type, v1_);
        if (list)
            for (auto pet = list->first; pet; pet = pet->next)
                if (pet->id == static_cast<unsigned>(guid))
                    return type;
    }
    return 0;
}
