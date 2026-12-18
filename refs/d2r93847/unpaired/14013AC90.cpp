// 0x000000014013AC90  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). Whether the unit's roster entry for a pet is of the given class, or, when asked, of a class in
// the same group (+0x08 of the class's record).

struct D2UnitStrc;

struct RosterPetEntry
{
    char _unk0x00[0x04];
    int nPetClass;                                     // +0x04
    char _unk0x08[0x0C - 0x08];
    int nOwnerId;                                      // +0x0C
};

struct PetTypeRecord
{
    char _unk0x00[0x08];
    int nGroup;                                        // +0x08
};

RosterPetEntry* sub_000000014013B270_FindEntry(int nPetId);   // 0x000000014013B270
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
PetTypeRecord* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataFlag, int nPetClass);   // 0x000000014013A4F0

// 0x000000014013AC90
bool sub_000000014013AC90_IsPetOfClass(D2UnitStrc* pUnit, int nPetId, int nPetClass, bool bSameGroup)
{
    RosterPetEntry* pEntry = sub_000000014013B270_FindEntry(nPetId);
    if (!pEntry)
    {
        return false;
    }

#line 751 "D2Client\\src\\Game\\RosterPets.cpp"
    if (pEntry->nOwnerId != UNITS_GetUnitId(pUnit, __FILE__, __LINE__))
    {
        return false;
    }

    if (pEntry->nPetClass != nPetClass)
    {
        if (!bSameGroup)
        {
            return false;
        }

        PetTypeRecord* pRecord = sub_000000014013A4F0_GetPetTypeRecord(UNITS_GetDataSet(pUnit), nPetClass);
        if (!pRecord || !pRecord->nGroup)
        {
            return false;
        }

        const int nEntryClass = pEntry->nPetClass;
        const unsigned char nDataFlag = UNITS_GetDataSet(pUnit);
        PetTypeRecord* pEntryRecord = sub_000000014013A4F0_GetPetTypeRecord(nDataFlag, nEntryClass);
        if (!pEntryRecord || pEntryRecord->nGroup != pRecord->nGroup)
        {
            return false;
        }
    }
    return true;
}
