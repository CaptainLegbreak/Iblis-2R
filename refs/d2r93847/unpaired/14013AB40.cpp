// 0x000000014013AB40  Source/D2Client/Game/RosterPets.cpp
// Roster pet getter; layout and shape from Iblis-Codex Source/D2Client/GAME/RosterPets.cpp (ROSTERPETS_FindEntry and
// friends), with the lookup going through the shared ROSTERPETS_FindRosterPet helper in D2R.

struct D2ClientEntryStrc
{
    int nValues[3];
};

struct D2RosterPetStrc
{
    short nClassId;                 // 0x00
    short unk0x02;
    int nType;                      // 0x04
    int dwUnitId;                   // 0x08
    int dwOwnerId;                  // 0x0C
    int nArg10;                     // 0x10
    int unused0x14[2];              // 0x14
    int nLifePercent;               // 0x1C
    int bDead;                      // 0x20
    D2ClientEntryStrc tEntry;       // 0x24
    D2RosterPetStrc* pNext;         // 0x30
};

D2RosterPetStrc* sub_000000014013B270(int nUnitId);   // 0x000000014013B270

// 0x000000014013AB40
D2ClientEntryStrc* sub_000000014013AB40_GetPetEntry(int nUnitId)
{
    D2RosterPetStrc* pPet = sub_000000014013B270(nUnitId);
    if (pPet)
    {
        return &pPet->tEntry;
    }
    return 0;
}
