// 0x000000014013ABC0  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). The id of the unit's pet of a given class in the client's roster, or -1. Unless asked for any,
// only a pet whose +0x20 is clear counts.

struct D2UnitStrc;

struct RosterPet
{
    char _unk0x00[0x04];
    int nPetClass;                                     // +0x04
    int nPetId;                                        // +0x08
    int nOwnerId;                                      // +0x0C
    char _unk0x10[0x20 - 0x10];
    int nState;                                        // +0x20
    char _unk0x24[0x30 - 0x24];
    RosterPet* pNext;                                  // +0x30
};

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330

// 0x000000014013ABC0
int sub_000000014013ABC0_FindPetId(D2UnitStrc* pUnit, int nPetClass, int bAny)
{
    if (!pUnit)
    {
        return -1;
    }

    RosterPet* pPet = gpRosterPets;
#line 404 "D2Client\\src\\Game\\RosterPets.cpp"
    const int nOwnerId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    for (; pPet; pPet = pPet->pNext)
    {
        if (pPet->nPetClass == nPetClass && pPet->nOwnerId == nOwnerId && (bAny || !pPet->nState))
        {
            return pPet->nPetId;
        }
    }
    return -1;
}
