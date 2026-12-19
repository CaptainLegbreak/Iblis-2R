#include "D2Assert.h"

struct StatList {
    unsigned char reserved[12];
    int nKey0C;
    int nKey10;
    int nKey14;
    int nKey18;
    int flags;
    int state;
    int unused;
    int ownerId;
    int ownerClass;
    unsigned char padding[56];
    StatList* previous;
    unsigned char extra[96];
    StatList* last;
};
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
};

// Walks the unit's dynamic stat lists from the last one back and returns the first with this state
// and key whose 0x10, 0x14 or 0x18 value matches its argument (-1 in the list skips that value).
// 0x0000000140254AF0
StatList* sub_0000000140254AF0(Unit* pUnit, int nState, int nKey, int nValue1, int nValue2, int nValue3)
{
    D2_ASSERT(pUnit);
    StatList* pStatList = pUnit->stats;
    if (pStatList && pStatList->flags < 0)
    {
        for (StatList* p = pStatList->last; p; p = p->previous)
        {
            if (p->state == nState && p->nKey0C == nKey)
            {
                if (p->nKey10 != -1 && p->nKey10 == nValue1)
                    return p;
                if (p->nKey14 != -1 && p->nKey14 == nValue2)
                    return p;
                if (p->nKey18 != -1 && p->nKey18 == nValue3)
                    return p;
            }
        }
    }
    return 0;
}
