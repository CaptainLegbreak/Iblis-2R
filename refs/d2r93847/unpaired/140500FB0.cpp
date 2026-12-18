// 0x0000000140500FB0  Source/D2Game/Player/PlayerPets.cpp
// D2R-only (player pets). Removes a pet from the game by unit id: a unit with flag 0x100 is freed at once
// (asserted); a monster whose MonStats flag (+0x3D, mask 0x141D996EC) says so dies (0x14044DB20), any other is put
// into its death mode for its owner (0x1404471E0 / 0x1404475C0). Then every player is told (0x140490D00, callback
// 0x140501D90). Monster names after D2MOO (MIT).
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2MonStatsTxt
{
    unsigned char pad0000[0x3D];
    unsigned char nFlags3D;                            // +0x3D
};

struct D2MonsterModeEvent
{
    unsigned char pad0000[0x10];
    D2UnitStrc* pOwner;                                // +0x10
    unsigned char pad0018[0x30 - 0x18];
};

struct PlayerPetsNotice
{
    int nPetId;                                        // +0x00
    int nUnused[6];                                    // +0x04
};

extern const unsigned int gPrimeEvilMask;   // 0x0000000141D996EC

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014048FE80
void sub_000000014048FA40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FA40
int sub_000000014034FB00_CheckUnitFlag(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00
void sub_000000014048FAA0_RemoveAndFreeUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FAA0
void sub_000000014034E8D0(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E8D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
void sub_000000014044DB20_KillUnit(D2GameStrc* pGame, D2UnitStrc* pVictim, D2UnitStrc* pKiller, int nFlag);   // 0x000000014044DB20
void sub_00000001404471E0_InitModeEvent(D2UnitStrc* pUnit, int nMode, D2MonsterModeEvent* pEvent);   // 0x00000001404471E0
D2UnitStrc* sub_0000000140490300_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
void sub_00000001404475C0_SetMode(D2GameStrc* pGame, D2MonsterModeEvent* pEvent, int nValue);   // 0x00000001404475C0
void sub_0000000140501D90_NotifyPlayer();   // 0x0000000140501D90
void sub_0000000140490D00_ForEachPlayer(D2GameStrc* pGame, void (*pfCallback)(), void* pContext);   // 0x0000000140490D00

inline unsigned int MONSTATS_HasFlag(const D2MonStatsTxt* pMonStatsTxt)
{
#line 910 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pMonStatsTxt);
    if (!pMonStatsTxt)
    {
        return 0;
    }

    return pMonStatsTxt->nFlags3D & gPrimeEvilMask;
}

inline bool PLAYERPETS_CanDie(D2UnitStrc* pPet)
{
#line 95 "D2Game\\src\\Player\\PlayerPets.cpp"
    D2_VERIFY(!sub_000000014034FB00_CheckUnitFlag(pPet, 0x100), false);
    return true;
}

// 0x0000000140500FB0
void sub_0000000140500FB0_RemovePet(D2GameStrc* pGame, int nPetId)
{
    D2UnitStrc* pPet = SUNIT_GetServerUnit(pGame, 1, nPetId);
    if (!pPet)
    {
        return;
    }

    sub_000000014048FA40(pGame, pPet);
    if (!PLAYERPETS_CanDie(pPet))
    {
        sub_000000014048FAA0_RemoveAndFreeUnit(pGame, pPet);
    }
    else
    {
        sub_000000014034E8D0(pPet, 1);
#line 102 "D2Game\\src\\Player\\PlayerPets.cpp"
        if (MONSTATS_HasFlag(DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pPet, __FILE__, __LINE__))))
        {
            sub_000000014044DB20_KillUnit(pGame, pPet, nullptr, 0);
        }
        else
        {
            D2MonsterModeEvent tEvent;
            sub_00000001404471E0_InitModeEvent(pPet, 0, &tEvent);
            tEvent.pOwner = sub_0000000140490300_GetOwner(pGame, pPet);
            sub_00000001404475C0_SetMode(pGame, &tEvent, 1);
        }
    }

    PlayerPetsNotice tNotice = {};
    tNotice.nPetId = nPetId;
    sub_0000000140490D00_ForEachPlayer(pGame, sub_0000000140501D90_NotifyPlayer, &tNotice);
}
