#include "D2Assert.h"

struct Link_14010D650;

#pragma pack(push, 1)
struct Unit_14010D650
{
    char pad00[0x34];
    Link_14010D650* pLink;   // 0x34
    int nState;              // 0x3C
    char pad40[0x12];
    int n52;                 // 0x52
};

struct Link_14010D650
{
    void* p00;                  // 0x00
    char pad08[0xC];
    Unit_14010D650* pUnit;      // 0x14
};
#pragma pack(pop)

int sub_000000014064E080(Link_14010D650* pLink);   // 0x000000014064E080
void sub_000000014064C150(Link_14010D650* pLink);   // 0x000000014064C150

// Detaches a unit in state 1 from its link: when the link is live, records 0x14064E080's result on the linked unit
// and closes the link (0x14064C150); then sets the linked unit to state 2 and clears both pointers. Asserts the unit
// no longer has a link.
// 0x000000014010D650
void sub_000000014010D650(Unit_14010D650* pUnit)
{
    if (pUnit->nState == 1)
    {
        Link_14010D650* pLink = pUnit->pLink;
        if (pLink->p00)
        {
            if (pLink->pUnit)
                pLink->pUnit->n52 = sub_000000014064E080(pLink);
            sub_000000014064C150(pLink);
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
