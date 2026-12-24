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
int sub_0000000140237600(D2UnitStrc*);                                                // 0x0000000140237600
int sub_00000001402376B0(D2UnitStrc*);                                                // 0x00000001402376B0
int UNITS_GetCollisionMask(Unit*);                                                      // 0x0000000140237960
void sub_0000000140264F90(D2ActiveRoomStrc*, int, int, unsigned, unsigned, unsigned); // 0x0000000140264F90
// non-original: reconstructed cached-size accessors from the observed shared refresh condition and field stores.
inline void Update(D2UnitStrc* unit)
{
    if (unit->cachedType != unit->dwUnitType || unit->cachedKind != unit->dwClassId)
    {
        unit->cachedType = unit->dwUnitType;
        unit->cachedKind = unit->dwClassId;
        unit->width = sub_0000000140237600(unit);
        unit->height = sub_00000001402376B0(unit);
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
// 0x0000000140237B70
void sub_0000000140237B70(D2UnitStrc* unit, D2ActiveRoomStrc* room, int x, int y)
{
    int width = Width(unit);
    int height = Height(unit);
    if (width && height)
        sub_0000000140264F90(room, x, y, width, height, UNITS_GetCollisionMask(reinterpret_cast<Unit*>(unit)));
}
