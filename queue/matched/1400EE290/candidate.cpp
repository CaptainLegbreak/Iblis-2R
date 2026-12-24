#include "D2Assert.h"

struct Link_1400EE290;

#pragma pack(push, 1)
struct Unit_1400EE290
{
    char pad00[0x34];
    Link_1400EE290* pLink;   // 0x34
    int nState;              // 0x3C
    char pad40[0x12];
    int n52;                 // 0x52
};

struct Link_1400EE290
{
    void* p00;                  // 0x00
    char pad08[0xC];
    Unit_1400EE290* pUnit;      // 0x14
};
#pragma pack(pop)

int sub_00000001405DE760(Link_1400EE290* pLink);   // 0x00000001405DE760
void sub_00000001405DC830(Link_1400EE290* pLink);   // 0x00000001405DC830

// Detaches a unit in state 1 from its link: when the link is live, records 0x1405DE760's result on the linked unit
// and closes the link (0x1405DC830); then sets the linked unit to state 2 and clears both pointers. Asserts the unit
// no longer has a link.
// 0x00000001400EE290
void sub_00000001400EE290(Unit_1400EE290* pUnit)
{
    if (pUnit->nState == 1)
    {
        Link_1400EE290* pLink = pUnit->pLink;
        if (pLink->p00)
        {
            if (pLink->pUnit)
                pLink->pUnit->n52 = sub_00000001405DE760(pLink);
            sub_00000001405DC830(pLink);
        }
        if (pLink->pUnit)
        {
            pLink->pUnit->nState = 2;
            pLink->pUnit->pLink = 0;
            pLink->pUnit = 0;
        }
    }
    D2_ASSERT(!pUnit->pLink);
}
