// 0x000000014013B1E0  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). Updates a roster pet's life; for a class 7 pet also sets the summoned unit's hit points.

struct D2UnitStrc;

struct RosterPet
{
    char _unk0x00[0x04];
    int nPetClass;                                     // +0x04
    int nPetId;                                        // +0x08
    int nOwnerId;                                      // +0x0C
    int nLife;                                         // +0x10
    char _unk0x14[0x1C - 0x14];
    int nLifePercent;                                  // +0x1C
    int nState;                                        // +0x20
    char _unk0x24[0x30 - 0x24];
    RosterPet* pNext;                                  // +0x30
};

class DamageAllocator
{
public:
    virtual void sub_Slot00() = 0;
    virtual void sub_Slot01() = 0;
    virtual void sub_Slot02() = 0;
    virtual void sub_Slot03() = 0;
    virtual void Free(void* pMemory) = 0;              // vtable +0x20
};

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2UnitStrc;

D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10

// 0x000000014013B270
static __declspec(noinline) RosterPet* sub_000000014013B270(int nPetId)
{
    for (RosterPet* pPet = gpRosterPets; pPet; pPet = pPet->pNext)
    {
        if (pPet->nPetId == nPetId)
        {
            return pPet;
        }
    }
    return nullptr;
}

// 0x000000014013B1E0
void sub_000000014013B1E0(int nPetId, int nLifePercent, unsigned short wLife)
{
    RosterPet* pPet = sub_000000014013B270(nPetId);
    if (!pPet)
    {
        return;
    }

    pPet->nLife = wLife;
    pPet->nLifePercent = nLifePercent;
    if (pPet->nPetClass == 7)
    {
        D2UnitStrc* pUnit = sub_000000014009A5D0_FindUnit(nPetId, 1);
        if (pUnit)
        {
            STATLIST_SetUnitStat(pUnit, 6, STATLIST_GetMaxLifeFromUnit(pUnit) * nLifePercent / 100, 0);
        }
    }
}
