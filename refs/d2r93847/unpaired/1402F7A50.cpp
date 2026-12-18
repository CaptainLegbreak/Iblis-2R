// Adapted from D2MOO's STATLIST_SetStatRemoveCallback (MIT); the callback carries the D2R table set.
struct D2UnitStrc;
struct D2StatListStrc;
using StatListRemoveCallback = void (*)(unsigned char, D2UnitStrc*, int, D2StatListStrc*);

struct D2StatListStrc
{
    char pad0[0x80];
    StatListRemoveCallback fpStatRemove;
};

// 0x00000001402F7A50
void STATLIST_SetStatRemoveCallback(D2StatListStrc* pStatList, StatListRemoveCallback pfStatRemove)
{
    if (pStatList)
        pStatList->fpStatRemove = pfStatRemove;
}

