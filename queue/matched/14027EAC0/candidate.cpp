#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Unit;
struct D2UnitStrc
{
    int dwUnitType;
    unsigned dwClassId;
    char pad[0x170];
    int cachedType;
    unsigned cachedKind;
    int width, height;
};
int sub_000000014027E550(D2UnitStrc*);                                                // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc*);                                                // 0x000000014027E600
int sub_000000014027E8B0(Unit*);                                                      // 0x000000014027E8B0
void sub_00000001402ACD00(D2ActiveRoomStrc*, int, int, unsigned, unsigned, unsigned); // 0x00000001402ACD00
// non-original: reconstructed cached-size accessors from the observed shared refresh condition and field stores.
inline void Update(D2UnitStrc* unit)
{
    if (unit->cachedType != unit->dwUnitType || unit->cachedKind != unit->dwClassId)
    {
        unit->cachedType = unit->dwUnitType;
        unit->cachedKind = unit->dwClassId;
        unit->width = sub_000000014027E550(unit);
        unit->height = sub_000000014027E600(unit);
    }
}
inline int Width(D2UnitStrc* unit)
{
    D2_ASSERT(unit);
    Update(unit);
    return unit->width;
}
inline int Height(D2UnitStrc* unit)
{
    D2_ASSERT(unit);
    Update(unit);
    return unit->height;
}
// non-original: equivalent established Unit prefix-view cast adapts the collision-mask declaration name.
// 0x000000014027EAC0
void sub_000000014027EAC0(D2UnitStrc* unit, D2ActiveRoomStrc* room, int x, int y)
{
    int width = Width(unit);
    int height = Height(unit);
    if (width && height)
        sub_00000001402ACD00(room, x, y, width, height, sub_000000014027E8B0(reinterpret_cast<Unit*>(unit)));
}
