// 0x000000014013B0C0  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). Refreshes the client-side alignment of every class-4 pet in the roster against the local player:
// a pet is friendly when it is the local player's, when 0x140138080 says its owner is (0 = friendly), or, for an
// unlisted monster, when 0x1402F32D0 says so; the result goes to 0x14009B5F0 and 0x14009B5C0.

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

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
RosterPet* sub_000000014013B270_FindEntry(int nPetId);   // 0x000000014013B270
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_00000001402F32D0(D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001402F32D0
int sub_0000000140138080(int nUnitId, int nOtherId);   // 0x0000000140138080
void sub_000000014009B5F0(D2UnitStrc* pUnit, int bFriendly);   // 0x000000014009B5F0
void sub_000000014009B5C0(D2UnitStrc* pUnit, int bFriendly);   // 0x000000014009B5C0

inline int ROSTERPETS_GetHostility(D2UnitStrc* pLocalPlayer, D2UnitStrc* pUnit, const RosterPet* pEntry)
{
    if (pLocalPlayer)
    {
#line 318 "D2Client\\src\\Game\\RosterPets.cpp"
        const int nLocalId = UNITS_GetUnitId(pLocalPlayer, __FILE__, __LINE__);
        if (!pEntry)
        {
            if (UNITS_GetUnitType(pLocalPlayer) == 1 && UNITS_GetUnitType(pUnit) == 1 && sub_00000001402F32D0(pLocalPlayer, pUnit))
            {
                return 0;
            }
        }
        else
        {
            if (pEntry->nOwnerId == nLocalId)
            {
                return 0;
            }

            return sub_0000000140138080(nLocalId, pEntry->nOwnerId);
        }
    }

    return 1;
}

// 0x000000014013B0C0
void sub_000000014013B0C0_UpdatePetAlignment()
{
    RosterPet* pPet = gpRosterPets;
    D2UnitStrc* pLocalPlayer = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId());
    for (; pPet; pPet = pPet->pNext)
    {
        if (pPet->nPetClass != 4)
        {
            continue;
        }

        D2UnitStrc* pUnit = sub_000000014009A5D0_FindUnit(pPet->nPetId, 1);
        if (!pUnit)
        {
            continue;
        }

#line 312 "D2Client\\src\\Game\\RosterPets.cpp"
        RosterPet* pEntry = sub_000000014013B270_FindEntry(UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
        const int bFriendly = ROSTERPETS_GetHostility(pLocalPlayer, pUnit, pEntry) == 0;
        sub_000000014009B5F0(pUnit, bFriendly);
        sub_000000014009B5C0(pUnit, bFriendly);
    }
}
