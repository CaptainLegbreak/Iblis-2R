// 0x00000001404FEB30  Source/D2Game/Player/PlayerPets.cpp
// D2R pet code: forwards to the pet spawner 0x140501550 with its flag set to 1 and the caller's spawn record.

struct D2GameStrc;
struct D2UnitStrc;
struct D2PetSpawnArgsStrc;

void* sub_0000000140501550(D2GameStrc* pGame, D2UnitStrc* pOwner, void* pArg, int nCount, int nFlag, D2PetSpawnArgsStrc* pArgs);   // 0x0000000140501550

// 0x00000001404FEB30
void* sub_00000001404FEB30_SpawnPets(D2GameStrc* pGame, D2UnitStrc* pOwner, void* pArg, int nCount, D2PetSpawnArgsStrc* pArgs)
{
    return sub_0000000140501550(pGame, pOwner, pArg, nCount, 1, pArgs);
}
