#include "D2Assert.h"
struct Unit { unsigned type; unsigned classId; char pad08[0x60]; unsigned short w68; };
void sub_0000000140293F90(Unit*, int*, int*, int*); // 0x0000000140293F90
// iblis: differs same unit/type/class/mode out-parameter prototype; this unit names its own unit struct
int sub_000000014054A6D0(Unit* unit, unsigned type, unsigned shownType, int mode); // 0x000000014054A6D0
int sub_000000014054A8D0(Unit* unit, unsigned type, unsigned classId, int value, unsigned short w68, void* data, int extra); // 0x000000014054A8D0

// Resolves the unit's displayed type, class and mode, then hands them on with the extra arguments.
// 0x000000014054A810
int sub_000000014054A810(Unit* unit, void* data, int extra, int mode)
{
    unsigned originalType;
    unsigned id;
    if (!unit)
    {
        originalType = 6;
        id = 0xFFFFFFFF;
    }
    else
    {
        originalType = unit->type;
        id = unit->classId;
    }
    unsigned type = originalType;
    unsigned classId = id;
    sub_0000000140293F90(unit, (int*)&type, (int*)&classId, &mode);
    int value = sub_000000014054A6D0(unit, originalType, type, mode);
    D2_ASSERT(unit);
    return sub_000000014054A8D0(unit, type, classId, value, unit->w68, data, extra);
}
