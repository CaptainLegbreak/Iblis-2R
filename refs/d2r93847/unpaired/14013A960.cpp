// 0x000000014013A960  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). How a pet in the client's roster relates to the local player: 1 when it is the local player's,
// 2 when its owner is in the local player's party (0x140136200 -> 0x140136570, 0xFFFF for none), 3 when its class
// lacks the flag at 0x141D996E0, else 0.

struct D2UnitStrc;
struct D2RosterUnit;

struct RosterPetEntry
{
    char _unk0x00[0x04];
    int nPetClass;                                     // +0x04
    char _unk0x08[0x0C - 0x08];
    int nOwnerId;                                      // +0x0C
};

struct PetTypeRecord
{
    char _unk0x00[0x04];
    unsigned char nFlags;                              // +0x04
};

extern const unsigned char gGreaterUndeadClassMask;   // 0x0000000141D996E0

RosterPetEntry* sub_000000014013B270_FindEntry(int nPetId);   // 0x000000014013B270
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
PetTypeRecord* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataFlag, int nPetClass);   // 0x000000014013A4F0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2RosterUnit* sub_0000000140136200_GetRosterUnit(int nUnitId);   // 0x0000000140136200
unsigned short sub_0000000140136570_GetPartyId(D2RosterUnit* pRosterUnit);   // 0x0000000140136570

// 0x000000014013A960
int sub_000000014013A960_GetPetRelation(int nPetId)
{
    RosterPetEntry* pEntry = sub_000000014013B270_FindEntry(nPetId);
    if (!pEntry)
    {
        return 0;
    }

    const int nPetClass = pEntry->nPetClass;
    const unsigned char nDataFlag = UNITS_GetDataSet(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()));
    PetTypeRecord* pRecord = sub_000000014013A4F0_GetPetTypeRecord(nDataFlag, nPetClass);
    if (!pRecord || !(pRecord->nFlags & gGreaterUndeadClassMask))
    {
        return 3;
    }

#line 278 "D2Client\\src\\Game\\RosterPets.cpp"
    const int nLocalId = UNITS_GetUnitId(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), __FILE__, __LINE__);
    if (pEntry->nOwnerId == nLocalId)
    {
        return 1;
    }

    const unsigned short nPartyId = sub_0000000140136570_GetPartyId(sub_0000000140136200_GetRosterUnit(nLocalId));
    if (nPartyId == 0xFFFF || nPartyId != sub_0000000140136570_GetPartyId(sub_0000000140136200_GetRosterUnit(pEntry->nOwnerId)))
    {
        return 0;
    }

    return 2;
}
