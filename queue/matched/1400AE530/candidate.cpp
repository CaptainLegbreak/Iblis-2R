// Puts state 54 on a unit: when one of its state lists already carries the state it is marked again; otherwise a new
// state list (flags 2, timeout 12) is made for the unit, given the state and its removal callback, and attached.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc
{
    char p00[0x1C];
    int flags;                              // 0x1C
    int state;                              // 0x20
    char p24[0x44];
    D2StatListStrc* next;                   // 0x68
    char p70[0x10];
    void (*pfRemove)(D2UnitStrc*, int, D2StatListStrc*);   // 0x80
    char p88[0x08];
    D2StatListStrc* first;                  // 0x90
    D2StatListStrc* second;                 // 0x98
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned id;                            // 0x08
    char p0C[0x7C];
    D2StatListStrc* stats;                  // 0x88
};

D2StatListStrc* FOG_AllocPool(unsigned nFlags, unsigned nTimeout, int nType, unsigned nId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void sub_00000001400AE520(void* p1, void* p2, int n3);   // 0x00000001400AE520
inline void SetRemoveCallback_1400AE530(D2StatListStrc* pList, void (*pfRemove)(D2UnitStrc*, int, D2StatListStrc*))
{
    if (pList)
        pList->pfRemove = pfRemove;
}

inline D2StatListStrc* GetStateList(D2UnitStrc* u, int state)
{
    D2_ASSERT(u);
    D2StatListStrc* p = u->stats;
    if (p && p->flags < 0 && state)
    {
        for (D2StatListStrc* it = p->first; it; it = it->next)
            if (it->state == state)
                return it;
        for (D2StatListStrc* it = p->second; it; it = it->next)
            if (it->state == state)
                return it;
    }
    return nullptr;
}

// 0x00000001400AE530
void sub_00000001400AE530(D2UnitStrc* pUnit)
{
    D2StatListStrc* pList = GetStateList(pUnit, 54);
    if (pList)
    {
        pList->state = 54;
        return;
    }
    pList = FOG_AllocPool(2, 12, pUnit->dwUnitType, pUnit->id);
    if (pList)
        pList->state = 54;
    // The removal callback's verified definition takes (void*, void*, int); the list's callback type is the verified one.
    SetRemoveCallback_1400AE530(pList, (void (*)(D2UnitStrc*, int, D2StatListStrc*))sub_00000001400AE520);
    Merge(pUnit, pList, 1);
}
