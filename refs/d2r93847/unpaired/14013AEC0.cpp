// 0x000000014013AEC0  D2Client\src\Game\RosterPets.cpp
// D2R-only (pets). Takes a pet out of the client's roster. A class 7 pet of the local player is only marked
// (+0x20) instead; the entry stays.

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

class FogAllocator
{
public:
    virtual void sub_Slot00() = 0;
    virtual void sub_Slot01() = 0;
    virtual void sub_Slot02() = 0;
    virtual void sub_Slot03() = 0;
    virtual void Free(void* pMemory) = 0;              // vtable +0x20
};

extern RosterPet* gpRosterPets;   // 0x0000000142A4DC10

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
FogAllocator* FOG_GetAllocator();   // 0x00000001412063C0

// 0x000000014013AEC0
void sub_000000014013AEC0_RemovePet(int nPetId)
{
    RosterPet* pPrevious = nullptr;
    for (RosterPet* pPet = gpRosterPets; pPet; pPet = pPet->pNext)
    {
        if (pPet->nPetId != nPetId)
        {
            pPrevious = pPet;
            continue;
        }

#line 206 "D2Client\\src\\Game\\RosterPets.cpp"
        if (pPet->nPetClass == 7 && pPet->nOwnerId == UNITS_GetUnitId(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()), __FILE__, __LINE__))
        {
            pPet->nState = 1;
            return;
        }

        if (pPrevious)
        {
            pPrevious->pNext = pPet->pNext;
        }
        else
        {
            gpRosterPets = pPet->pNext;
        }
        FOG_GetAllocator()->Free(pPet);
        return;
    }
}
