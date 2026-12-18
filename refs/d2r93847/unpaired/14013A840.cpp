// 0x000000014013A840  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). How many of the unit's pets of a given kind the client's roster holds.

struct D2UnitStrc;

struct RosterPet
{
    unsigned short nPetType;                           // +0x00
    char _unk0x02[0x0C - 0x02];
    int nOwnerId;                                      // +0x0C
    char _unk0x10[0x30 - 0x10];
    RosterPet* pNext;                                  // +0x30
};

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330

// 0x000000014013A840
int sub_000000014013A840_CountPets(D2UnitStrc* pUnit, unsigned short nPetType)
{
    RosterPet* pPet = gpRosterPets;
#line 381 "D2Client\\src\\Game\\RosterPets.cpp"
    const int nOwnerId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    int nCount = 0;
    for (; pPet; pPet = pPet->pNext)
    {
        if (pPet->nPetType == nPetType && pPet->nOwnerId == nOwnerId)
        {
            ++nCount;
        }
    }
    return nCount;
}
