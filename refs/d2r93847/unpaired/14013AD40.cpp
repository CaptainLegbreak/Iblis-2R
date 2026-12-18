// 0x000000014013AD40  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). Calls the callback for each of the unit's pets in the client's roster that is a unit the client
// knows. The next entry is read first, so the callback may remove the current one.

struct D2UnitStrc;

struct RosterPet
{
    char _unk0x00[0x08];
    int nPetId;                                        // +0x08
    int nOwnerId;                                      // +0x0C
    char _unk0x10[0x30 - 0x10];
    RosterPet* pNext;                                  // +0x30
};

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0

// 0x000000014013AD40
void sub_000000014013AD40_ForAllPets(D2UnitStrc* pUnit, void (*pfCallback)(D2UnitStrc*, D2UnitStrc*, void*), void* pContext)
{
    RosterPet* pPet = gpRosterPets;
#line 670 "D2Client\\src\\Game\\RosterPets.cpp"
    const int nOwnerId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    while (pPet)
    {
        RosterPet* pNext = pPet->pNext;
        if (pPet->nOwnerId == nOwnerId)
        {
            D2UnitStrc* pPetUnit = sub_000000014009A5D0_FindUnit(pPet->nPetId, 1);
            if (pPetUnit)
            {
                pfCallback(pUnit, pPetUnit, pContext);
            }
        }
        pPet = pNext;
    }
}
