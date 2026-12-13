#include "D2Assert.h"

struct Data_1404317B0
{
    char pad[0x32];
    unsigned char nFlags;   // 0x32
};
struct Ref_1404317B0
{
    Data_1404317B0* pData;   // 0x00
};
struct State_1404317B0
{
    char pad[0x11];
    unsigned char bEnabled;   // 0x11
    char pad12[2];
    unsigned char nMode;   // 0x14
};

// Whether the skill (0x16F or 0x196) is allowed for this state and reference.
// 0x00000001404317B0
bool sub_00000001404317B0(State_1404317B0* pState, unsigned short nSkillId, void* pUnused, Ref_1404317B0* pRef)
{
    if (!pState->bEnabled)
    {
        return false;
    }
    D2_ASSERT(pRef);
    const unsigned char nFlags = pRef->pData->nFlags;
    if (nFlags & 1)
    {
        return false;
    }
    if (nSkillId == 0x16F)
    {
        if (nFlags & 2 || pState->nMode == 1)
        {
            return true;
        }
    }
    else if (nSkillId == 0x196)
    {
        if (!(nFlags & 0x20))
        {
            return true;
        }
    }
    return false;
}
