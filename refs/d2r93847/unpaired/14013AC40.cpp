// 0x000000014013AC40  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). Whether the unit is in the client's pet roster.

struct D2UnitStrc;

struct RosterPet
{
    char _unk0x00[0x0C];
    int nUnitId;                                       // +0x0C
    char _unk0x10[0x30 - 0x10];
    RosterPet* pNext;                                  // +0x30
};

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330

// 0x000000014013AC40
int sub_000000014013AC40_IsInRoster(D2UnitStrc* pUnit)
{
    RosterPet* pPet = gpRosterPets;
#line 425 "D2Client\\src\\Game\\RosterPets.cpp"
    const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    for (; pPet; pPet = pPet->pNext)
    {
        if (pPet->nUnitId == nUnitId)
        {
            return 1;
        }
    }
    return 0;
}
