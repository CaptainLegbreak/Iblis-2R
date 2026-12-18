// 0x000000014013ADD0  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). Calls the callback for each of the unit's pets in the client's roster that is of the given class,
// or, when asked, of a class in the same group (+0x08 of the class's record), and is a unit the client knows. The
// next entry is read first, as in 0x14013AD40.

struct D2UnitStrc;

struct RosterPet
{
    char _unk0x00[0x04];
    int nPetClass;                                     // +0x04
    int nPetId;                                        // +0x08
    int nOwnerId;                                      // +0x0C
    char _unk0x10[0x30 - 0x10];
    RosterPet* pNext;                                  // +0x30
};

struct PetTypeRecord
{
    char _unk0x00[0x08];
    int nGroup;                                        // +0x08
};

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10

int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
PetTypeRecord* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataFlag, int nPetClass);   // 0x000000014013A4F0
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0

// 0x000000014013ADD0
void sub_000000014013ADD0_ForPetsOfClass(D2UnitStrc* pUnit, void (*pfCallback)(D2UnitStrc*, D2UnitStrc*, void*), void* pContext, int nPetClass, bool bSameGroup)
{
    const unsigned char nDataFlag = UNITS_GetDataSet(pUnit);
    int nGroup = 0;
    PetTypeRecord* pRecord = sub_000000014013A4F0_GetPetTypeRecord(nDataFlag, nPetClass);
    if (pRecord)
    {
        nGroup = pRecord->nGroup;
    }

    RosterPet* pPet = gpRosterPets;
#line 703 "D2Client\\src\\Game\\RosterPets.cpp"
    const int nOwnerId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    while (pPet)
    {
        RosterPet* pNext = pPet->pNext;
        if (pPet->nOwnerId == nOwnerId)
        {
            bool bMatch = pPet->nPetClass == nPetClass;
            if (!bMatch && bSameGroup && nGroup)
            {
                PetTypeRecord* pPetRecord = sub_000000014013A4F0_GetPetTypeRecord(nDataFlag, pPet->nPetClass);
                bMatch = pPetRecord && pPetRecord->nGroup == nGroup;
            }

            if (bMatch)
            {
                D2UnitStrc* pPetUnit = sub_000000014009A5D0_FindUnit(pPet->nPetId, 1);
                if (pPetUnit)
                {
                    pfCallback(pUnit, pPetUnit, pContext);
                }
            }
        }
        pPet = pNext;
    }
}
