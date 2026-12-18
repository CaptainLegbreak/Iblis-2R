// 0x0000000140520F80  Source/D2Game/Skills/SkillWar.cpp
// Pet-type naming and callback shape follow D2MOO (MIT); layout is build-specific.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0000[0x112];
    signed char nPetType;
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12e0];
    unsigned long long nPetTypeTxtRecordCount;
};

struct WarlockPetSkillArgsStrc
{
    const D2SkillsTxt* pSkillsTxt;
    int nSkillId;
    int nSkillLevel;
    int nMode;
};

using WarlockPetCallback = void (*)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, void*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(int nDataSet, int nSkillId); // 0x0000000140097790
int sub_00000001402B4420(int nDataSet); // 0x00000001402B4420
const D2DataTablesStrc* DATATBLS_GetDataTables(int nDataSet); // 0x0000000140300A90
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
void sub_000000014034E790(D2UnitStrc* pUnit, int bOn); // 0x000000014034E790
int sub_00000001404FF0E0(D2UnitStrc* pPlayer, int nPetType, bool bArg); // 0x00000001404FF0E0
int sub_00000001404FF480(D2UnitStrc* pPlayer); // 0x00000001404FF480
void sub_00000001404FF990(D2GameStrc* pGame, D2UnitStrc* pPlayer, WarlockPetCallback pCallback, void* pArg, bool bArg); // 0x00000001404FF990
void sub_00000001404FFA70(D2GameStrc* pGame, D2UnitStrc* pPlayer, WarlockPetCallback pCallback, void* pArg, int nPetType, bool bArg); // 0x00000001404FFA70
void sub_0000000140521320(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, void* pArg); // 0x0000000140521320

// 0x0000000140520F80
int sub_0000000140520F80_ApplyPetSkill(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nSkillId, int nSkillLevel)
{
    if (UNITS_GetUnitType(pPlayer) == 0)
    {
        if (const auto* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
        {
            sub_000000014034E790(pPlayer, 1);
            WarlockPetSkillArgsStrc tArgs;
            tArgs.pSkillsTxt = pSkillsTxt;
            tArgs.nSkillId = nSkillId;
            tArgs.nSkillLevel = nSkillLevel;
            const int nPetType = tArgs.pSkillsTxt->nPetType;
            unsigned int nPetMode;
            if (nPetType <= 0)
                nPetMode = sub_00000001404FF480(pPlayer);
            else
            {
                const auto nSize = DATATBLS_GetDataTables(pGame->nDataSet)->nPetTypeTxtRecordCount;
                const int nCount = static_cast<int>(nSize);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
                D2_ASSERT(static_cast<unsigned long long>(nCount) == nSize && nCount >= 0);
                if (nPetType < nCount)
                    nPetMode = sub_00000001404FF0E0(pPlayer, nPetType, true);
                else
                    nPetMode = sub_00000001404FF480(pPlayer);
            }

            switch (nPetMode)
            {
            default:
            case 1:
                tArgs.nMode = 0;
                break;
            case 2:
                tArgs.nMode = 1;
                break;
            case 3:
                tArgs.nMode = 2;
                break;
            }

            if (nPetType > 0 && nPetType < sub_00000001402B4420(pGame->nDataSet))
            {
                sub_00000001404FFA70(pGame, pPlayer, sub_0000000140521320, &tArgs, nPetType, true);
                return 1;
            }

            sub_00000001404FF990(pGame, pPlayer, sub_0000000140521320, &tArgs, false);
            return 1;
        }
    }
    return 0;
}